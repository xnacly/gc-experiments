#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint64_t state;
} Rng;

// splitmix64
static inline uint64_t Rng_next(Rng *r) {
  uint64_t z = (r->state += 0x9e3779b97f4a7c15);
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
  z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
  return z ^ (z >> 31);
}

static inline size_t Rng_below(Rng *r, size_t n) { return Rng_next(r) % n; }
