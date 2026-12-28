#pragma once
#include "root.h"
#include "value.h"

typedef struct {
  void *ctx;
  void (*Init)(void *ctx, size_t heap_size);
  bool (*Alloc)(void *ctx, Value **slot, Tag tag, size_t len);
  void (*Write)(void *ctx, Value **slot, Value *v);
  void (*Collect)(void *ctx, Roots *roots);
  void (*Die)(void *ctx);
} Gc;

extern Gc bump;
extern Gc copying;

bool Gc_alloc(Gc *gc, Roots *roots, Value **slot, Tag tag, size_t len);
void Gc_pop(Gc *gc, Roots *roots, size_t scope);
