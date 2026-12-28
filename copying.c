/*
 * Semispace copying garbage collector as described in Chapter 4
 */
#include "common/gc.h"
#include "common/page.h"

typedef struct {
  Page from;
  Page to;
} C;

static void C_init(void *ctx, size_t heap_size) {
  C *c = ctx;
  Page_init(&c->from, heap_size / 2);
  Page_init(&c->to, heap_size / 2);
}

static bool C_alloc(void *ctx, Value **slot, Tag tag, size_t len) {
  C *c = ctx;
  Value *v = Page_alloc(&c->from, Value_size(tag, len));
  if (v == NULL)
    return false;
  Value_init(v, tag, len);
  *slot = v;
  return true;
}

static void C_write(void *, Value **slot, Value *v) { *slot = v; }

static void C_collect(void *ctx, Roots *roots) {
  C *c = ctx;
  for (size_t i = 0; i < roots->len; i++) {
    Value **root = roots->slots[i];
  }
}

static void C_die(void *ctx) {
  C *c = ctx;
  Page_kill(&c->from);
  Page_kill(&c->to);
}

static C state;

Gc copying = {
    .ctx = &state,
    .Init = C_init,
    .Alloc = C_alloc,
    .Write = C_write,
    .Collect = C_collect,
    .Die = C_die,
};
