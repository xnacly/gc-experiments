#pragma once
#include <stddef.h>
#include <stdint.h>

typedef enum {
  ATOM,
  STRING,
  RECORD,
  ARRAY,
} Tag;

typedef struct Value Value;

typedef struct {
  Value *key;
  Value *value;
} Field;

struct Value {
  Tag tag;
  union {
    uint64_t atom;
    struct {
      size_t len;
      union {
        char string[]; // no NUL term
        Field record[];
        Value *array[];
      };
    };
  };
};

size_t Value_size(Tag tag, size_t len);
void Value_init(Value *v, Tag tag, size_t len);
