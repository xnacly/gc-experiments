#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint8_t *start;
  size_t len;
  size_t cap;
} Page;

void Page_init(Page *p, size_t cap);
void *Page_alloc(Page *p, size_t size);
void Page_kill(Page *p);
