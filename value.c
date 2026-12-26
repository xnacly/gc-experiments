#include "value.h"

#include <stdlib.h>

size_t Value_size(Tag tag, size_t len) {
  switch (tag) {
  case ATOM:
    return offsetof(Value, atom) + sizeof(uint64_t);
  case STRING:
    return offsetof(Value, string) + len;
  case RECORD:
    return offsetof(Value, record) + len * sizeof(Field);
  case ARRAY:
    return offsetof(Value, array) + len * sizeof(Value *);
  }
  abort(); // invalid tag, most likely a corrupted heap
}
