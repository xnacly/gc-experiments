/*
 * Baseline garbage collector without collection :O
 *
 * Just baselining for hightest possible throughput, alloc speed and lowest (no)
 * memory overhead
 */

#include "common/gc.h"
#include "common/page.h"
static void Bump_init(void *ctx, size_t heap_size) {
  Page_init(ctx, heap_size);
}
static bool Bump_alloc(void *ctx, Value **slot, Tag tag, size_t len) {
  Value *v = Page_alloc(ctx, Value_size(tag, len));
  if (v == NULL)
    return false;
  Value_init(v, tag, len);
  *slot = v;
  return true;
}
static void Bump_write(void *, Value **slot, Value *v) { *slot = v; }
static void Bump_collect(void *, Roots *) {}
static void Bump_die(void *ctx) { Page_kill(ctx); }
static Page state;
Gc bump = {
    .ctx = &state,
    .Init = Bump_init,
    .Alloc = Bump_alloc,
    .Write = Bump_write,
    .Collect = Bump_collect,
    .Die = Bump_die,
};
