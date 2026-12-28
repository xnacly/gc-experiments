#include "gc.h"

bool Gc_alloc(Gc *gc, Roots *roots, Value **slot, Tag tag, size_t len) {
  if (gc->Alloc(gc->ctx, slot, tag, len))
    return true;
  gc->Collect(gc->ctx, roots);
  return gc->Alloc(gc->ctx, slot, tag, len);
}

void Gc_pop(Gc *gc, Roots *roots, size_t scope) {
  while (roots->len > scope)
    gc->Write(gc->ctx, roots->slots[--roots->len], NULL);
}
