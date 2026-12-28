#include "page.h"
#include "value.h"

#include <assert.h>
#include <sys/mman.h>
#include <unistd.h>

void Page_init(Page *p, size_t cap) {
  size_t page_size = sysconf(_SC_PAGESIZE);
  *p = (Page){0};
  p->cap = (cap + page_size - 1) & ~(page_size - 1);
  p->start = mmap(NULL, p->cap, PROT_READ | PROT_WRITE,
                  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  assert(p->start != MAP_FAILED);
}

void *Page_alloc(Page *p, size_t size) {
  size_t align = alignof(Value);
  size = (size + align - 1) & ~(align - 1);
  if (size > p->cap - p->len)
    return NULL;
  uint8_t *start = p->start + p->len;
  p->len += size;
  return start;
}

void Page_kill(Page *p) {
  if (p->start == NULL)
    return;
  munmap(p->start, p->cap);
  *p = (Page){0};
}
