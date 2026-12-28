#pragma once
#include "common/gc.h"

typedef bool (*Scenario)(Gc *gc, Roots *roots, uint64_t seed, uint64_t *hash);

bool request(Gc *gc, Roots *roots, uint64_t seed, uint64_t *hash);
