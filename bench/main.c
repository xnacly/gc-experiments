#include "bench.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define SEED 42
#define MB ((size_t)1 << 20)

static const struct {
  const char *name;
  Gc *gc;
  size_t heap_size;
} gcs[] = {
    {"bump", &bump, 1024 * MB},
    {"copying", &copying, 4 * MB},
};

static const struct {
  const char *name;
  Scenario run;
} scenarios[] = {
    {"request", request},
};

static double now_ms(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

int main(int argc, char **argv) {
  bool found = false;
  for (size_t i = 0; i < sizeof(gcs) / sizeof(*gcs); i++) {
    if (argc > 1 && strcmp(argv[1], gcs[i].name) != 0)
      continue;
    found = true;
    Gc *gc = gcs[i].gc;
    for (size_t j = 0; j < sizeof(scenarios) / sizeof(*scenarios); j++) {
      Roots roots = {0};
      uint64_t hash = 0;
      gc->Init(gc->ctx, gcs[i].heap_size);
      double start = now_ms();
      bool ok = scenarios[j].run(gc, &roots, SEED, &hash);
      double ms = now_ms() - start;
      gc->Die(gc->ctx);

      printf("%-10s %-10s %10.2fms  ", gcs[i].name, scenarios[j].name, ms);
      if (ok)
        printf("%016lx\n", hash);
      else
        printf("out of memory\n");
    }
  }
  if (!found) {
    fprintf(stderr, "unknown gc: %s\n", argv[1]);
    return 1;
  }
}
