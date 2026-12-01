#ifndef AOC_STRING
#define AOC_STRING

#include "prelude.h"
#include "vector.c"
#include <stdlib.h>
#include <string.h>

#define WHITESPACE " \r\t\n"

typedef struct String {
  const unsigned char *data;
  usize len;
} String;

String String_mk(const unsigned char *data, usize len) {
  return (String){data, len};
}

String String_mkCopy(const unsigned char *data, usize len) {
  const unsigned char *mem = malloc(len);
  memcpy((void *)mem, data, len);

  return String_mk(mem, len);
}

char String_get(const String *self, usize index) {
  if (index < self->len)
    return self->data[index];
  else
    die("String_get OOB");
}

bool String_containsChar(const String *self, const unsigned char needle) {
  for (usize i = 0; i < self->len; ++i) {
    if (needle == self->data[i]) {
      return true;
    }
  }

  return false;
}

static inline bool String_contains(const String *self, const String *needle) {
  if (needle->len > self->len)
    return false;

  if (1 == needle->len)
    return strchr((const char *)self->data, (char)needle->data[0]);

  die("unimplemented");
}

static inline const char *String_toCStr(const String *self, char *buf,
                                        usize capacity) {
  if (self->len >= capacity)
    return NULL;

  memcpy(buf, self->data, self->len);
  buf[self->len] = (char)0;

  return buf;
}

static inline Vector(String)
    String_splitOnChar(const String *self, const unsigned char needle) {
  Vector(String) acc = Vector_mk(String);
  u32 index = 0, scratchIndex = 0;
  unsigned char scratch[self->len + 1];

  // There is certainly a better way to do this
  while (index < self->len) {
    // accumulate into scratch while not matches
    while (index < self->len) {
      unsigned char curr = String_get(self, index);
      index++;
      if (curr != needle) {
        scratch[scratchIndex] = curr;
      } else
        break;
    }

    // Skip while matches
    while (index < self->len) {
      unsigned char curr = String_get(self, index);
      if (curr != needle) {
        String slice = String_mkCopy(scratch, scratchIndex);
        Vector_push(&acc, slice);
        scratchIndex = 0;
        break;
      } else
        index++;
    }
  }

  return acc;
}

static inline String String_trim(const String *self) {
  usize idx = 0;

  while (!strchr(WHITESPACE, String_get(self, idx)))
    idx++;

  usize end = self->len - 1;
  while (!strchr(WHITESPACE, String_get(self, end)))
    end--;

  return String_mkCopy(&self->data[idx], end - idx);
}

static inline i32 String_toInt(const String *self) {
  char temp[self->len + 1];
  const char *buf = String_toCStr(self, temp, self->len + 1);

  return atoi(buf);
}

#endif // !AOC_STRING
