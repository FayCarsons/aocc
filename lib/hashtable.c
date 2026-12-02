#include <assert.h>
#ifndef HASHTABLE_NAME
#error "pls define HASHTABLE_NAME, HASHTABLE_KEY, HASHTABLE_VALUE owo"
#endif

#include "hash.h"
#include "prelude.h"
#include "vector.c"

#define HASHTABLE_CAT_(a, b) a##_##b
#define HASHTABLE_CAT(a, b) HASHTABLE_CAT_(a, b)
#define HASHTABLE_FN(f) HASHTABLE_CAT(HASHTABLE_NAME, f)
#define HASHTABLE_ENTRY HASHTABLE_CAT(HASHTABLE_NAME, Entry)

typedef struct {
  HASHTABLE_KEY key;
  HASHTABLE_VALUE value;
} HASHTABLE_ENTRY;

typedef struct {
  usize capacity, len;
  Vector(HASHTABLE_ENTRY) buckets;
} HASHTABLE_NAME;
