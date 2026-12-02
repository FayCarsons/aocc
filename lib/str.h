#pragma once

#include "prelude.h"
#include "vector.c"
#include <stdlib.h>
#include <string.h>

#define WHITESPACE " \r\t\n"

typedef struct String {
  const Char *data;
  usize len;
} String;

String String_mk(const Char *data, usize len) { return (String){data, len}; }

String String_mkCopy(const Char *data, usize len) {
  const Char *mem = malloc(len);
  memcpy((void *)mem, data, len);

  return String_mk(mem, len);
}

Char String_get(const String *self, usize index) {
  if (index < self->len)
    return self->data[index];
  else
    die("String_get OOB");
}

bool String_containsChar(const String *self, const Char needle) {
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

static inline const Char *String_toCStr(const String *self, Char *buf,
                                        usize capacity) {
  if (self->len >= capacity)
    return nullptr;

  memcpy(buf, self->data, self->len);
  buf[self->len] = (Char)0;

  return buf;
}

static inline Vector(String)
    String_splitOnChar(const String *self, Char needle) {
  Vector(String) acc = Vector_mk(String);
  const Char *p = self->data, *end = self->data + self->len;

  while (p < end) {
    const Char *hit = memchr(p, needle, (usize)(end - p));
    const Char *stop = hit ? hit : end;

    if (stop > p)
      Vector_push(&acc, String_mk(p, (usize)(stop - p)));

    p = stop + 1;
  }

  return acc;
}

static inline String String_trim(const String *self) {
  usize idx = 0;

  while (strchr(WHITESPACE, String_get(self, idx)))
    idx++;

  usize end = self->len - 1;
  while (strchr(WHITESPACE, String_get(self, end)))
    end--;

  return String_mkCopy(&self->data[idx], end - idx + 1);
}

static inline i32 String_toInt(const String *self) {
  char temp[self->len + 1];
  const Char *buf = String_toCStr(self, (Char *)temp, self->len + 1);

  return atoi((const char *)buf);
}

static inline Vector(Char) String_toVec(const String *self) {
  Vector(Char) acc = Vector_withCapacity(Char, self->len);

  for (usize idx = 0; idx < self->len; ++idx)
    Vector_push(&acc, self->data[idx]);

  return acc;
}
