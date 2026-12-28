#include "bench.h"
#include "common/rng.h"

#define REQUESTS 100000
#define CACHE_LEN 256
#define CACHE_PERCENT 10
#define MAX_DEPTH 3
#define MAX_FIELDS 6
#define MAX_ITEMS 8
#define MAX_KEY_LEN 12
#define MAX_STRING_LEN 128

typedef struct {
  Gc *gc;
  Roots *roots;
  Rng rng;
} R;

static bool string(R *r, Value **slot, size_t max_len) {
  size_t len = 1 + Rng_below(&r->rng, max_len);
  if (!Gc_alloc(r->gc, r->roots, slot, STRING, len))
    return false;
  for (size_t i = 0; i < len; i++)
    (*slot)->string[i] = 'a' + Rng_below(&r->rng, 26);
  return true;
}

static bool tree(R *r, Value **slot, size_t depth);

static bool record(R *r, Value **slot, size_t depth) {
  Gc *gc = r->gc;
  size_t len = 1 + Rng_below(&r->rng, MAX_FIELDS);
  if (!Gc_alloc(gc, r->roots, slot, RECORD, len))
    return false;
  for (size_t i = 0; i < len; i++) {
    size_t scope = r->roots->len;
    ROOT(r->roots, key) = NULL;
    ROOT(r->roots, value) = NULL;
    if (!string(r, &key, MAX_KEY_LEN) || !tree(r, &value, depth - 1))
      return false;
    gc->Write(gc->ctx, &(*slot)->record[i].key, key);
    gc->Write(gc->ctx, &(*slot)->record[i].value, value);
    Gc_pop(gc, r->roots, scope);
  }
  return true;
}

static bool array(R *r, Value **slot, size_t depth) {
  Gc *gc = r->gc;
  size_t len = Rng_below(&r->rng, MAX_ITEMS + 1);
  if (!Gc_alloc(gc, r->roots, slot, ARRAY, len))
    return false;
  for (size_t i = 0; i < len; i++) {
    size_t scope = r->roots->len;
    ROOT(r->roots, item) = NULL;
    if (!tree(r, &item, depth - 1))
      return false;
    gc->Write(gc->ctx, &(*slot)->array[i], item);
    Gc_pop(gc, r->roots, scope);
  }
  return true;
}

static bool tree(R *r, Value **slot, size_t depth) {
  switch (Rng_below(&r->rng, depth > 0 ? 4 : 2)) {
  case 0:
    if (!Gc_alloc(r->gc, r->roots, slot, ATOM, 0))
      return false;
    (*slot)->atom = Rng_next(&r->rng);
    return true;
  case 1:
    return string(r, slot, MAX_STRING_LEN);
  case 2:
    return record(r, slot, depth);
  default:
    return array(r, slot, depth);
  }
}

static uint64_t mix(uint64_t hash, uint64_t x) {
  return (hash ^ x) * 0x100000001b3;
}

static uint64_t hash_tree(uint64_t hash, Value *v) {
  if (v == NULL)
    return mix(hash, UINT64_MAX);
  hash = mix(hash, v->tag);
  if (v->tag == ATOM)
    return mix(hash, v->atom);
  hash = mix(hash, v->len);
  for (size_t i = 0; i < v->len; i++) {
    if (v->tag == STRING) {
      hash = mix(hash, v->string[i]);
    } else if (v->tag == RECORD) {
      hash = hash_tree(hash, v->record[i].key);
      hash = hash_tree(hash, v->record[i].value);
    } else {
      hash = hash_tree(hash, v->array[i]);
    }
  }
  return hash;
}

bool request(Gc *gc, Roots *roots, uint64_t seed, uint64_t *hash) {
  R r = {gc, roots, {seed}};
  size_t outer = roots->len;
  ROOT(roots, cache) = NULL;
  if (!Gc_alloc(gc, roots, &cache, ARRAY, CACHE_LEN))
    return false;

  for (size_t i = 0; i < REQUESTS; i++) {
    size_t scope = roots->len;
    ROOT(roots, body) = NULL;
    if (!record(&r, &body, MAX_DEPTH))
      return false;
    if (Rng_below(&r.rng, 100) < CACHE_PERCENT)
      gc->Write(gc->ctx, &cache->array[Rng_below(&r.rng, CACHE_LEN)], body);
    Gc_pop(gc, roots, scope);
  }

  *hash = hash_tree(0xcbf29ce484222325, cache);
  Gc_pop(gc, roots, outer);
  return true;
}
