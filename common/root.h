#pragma once
#include "value.h"
#include <assert.h>

#define ROOTS_MAX 1024

typedef struct {
  Value **slots[ROOTS_MAX];
  size_t len;
} Roots;

static inline Value **Roots_push(Roots *r, Value **slot) {
  assert(r->len < ROOTS_MAX);
  r->slots[r->len++] = slot;
  return slot;
}

// ROOT(&roots, x) = y;
#define ROOT(roots, name)                                                      \
  Value *name = NULL;                                                          \
  *Roots_push((roots), &name)
