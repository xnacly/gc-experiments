#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

#define SPACE_MULTIPLIER 16

typedef struct {
  uint8_t *start;
  size_t len;
  size_t cap;
} Space;
typedef struct {
  Space from;
  Space to;
} C;

void Space_init(Space *s) {
  size_t page_size = sysconf(_SC_PAGESIZE);
  *s = (Space){0};
  s->cap = SPACE_MULTIPLIER * page_size;
  s->start = (uint8_t *)mmap(NULL, s->cap, PROT_READ | PROT_WRITE,
                             MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  assert(s->start != MAP_FAILED);
}
void Space_kill(Space *s) {
  if (s->start == NULL)
    return;
  munmap(s->start, s->cap);
  *s = (Space){0};
}
void C_init(C *c) {
  Space_init(&c->from);
  Space_init(&c->to);
}
uint8_t C_alloc(C *c, size_t size) { return NULL; }
void C_collect(C *c) {}
void C_kill(C *c) {
  Space_kill(&c->from);
  Space_kill(&c->to);
}

int main(void) {
  C c = {0};
  C_init(&c);

  C_kill(&c);
}
