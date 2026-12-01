#ifndef AOC_HASH
#define AOC_HASH

#include "prelude.h"
#include <math.h>
#include <string.h>

static inline u64 hashMix(u64 x) {
  x ^= x >> 30;
  x *= 0xbf58476d1ce4e5b9;
  x ^= x >> 27;
  x *= 0x94d049bb133111eb;
  x ^= x >> 31;
  return x;
}

#define AOC_HASH_INT(name, T)                                                  \
  static inline u64 name(T x) { return hashMix((u64)x); }

AOC_HASH_INT(hashBool, bool)
AOC_HASH_INT(hashChar, char)
AOC_HASH_INT(hashSChar, signed char)
AOC_HASH_INT(hashUChar, unsigned char)
AOC_HASH_INT(hashShort, short)
AOC_HASH_INT(hashUShort, unsigned short)
AOC_HASH_INT(hashInt, int)
AOC_HASH_INT(hashUInt, unsigned int)
AOC_HASH_INT(hashLong, long)
AOC_HASH_INT(hashULong, unsigned long)
AOC_HASH_INT(hashLLong, long long)
AOC_HASH_INT(hashULLong, unsigned long long)

// Must agree with cmp: -0.0 equals 0.0 and every NaN equals every other NaN.
static inline u64 hashDouble(double x) {
  if (isnan(x))
    x = NAN;
  else if (x == 0)
    x = 0;

  u64 bits;
  memcpy(&bits, &x, sizeof bits);
  return hashMix(bits);
}

static inline u64 hashFloat(float x) { return hashDouble(x); }

// long double has padding bytes on x86; narrowing only adds collisions.
static inline u64 hashLDouble(long double x) { return hashDouble((double)x); }

static inline u64 hashStr(const char *s) {
  u64 h = 0xcbf29ce484222325;
  for (; *s; ++s) {
    h ^= (unsigned char)*s;
    h *= 0x100000001b3;
  }
  return hashMix(h);
}

#define hash(x)                                                                \
  _Generic((x),                                                                \
      bool: hashBool,                                                          \
      char: hashChar,                                                          \
      signed char: hashSChar,                                                  \
      unsigned char: hashUChar,                                                \
      short: hashShort,                                                        \
      unsigned short: hashUShort,                                              \
      int: hashInt,                                                            \
      unsigned int: hashUInt,                                                  \
      long: hashLong,                                                          \
      unsigned long: hashULong,                                                \
      long long: hashLLong,                                                    \
      unsigned long long: hashULLong,                                          \
      float: hashFloat,                                                        \
      double: hashDouble,                                                      \
      long double: hashLDouble,                                                \
      char *: hashStr,                                                         \
      const char *: hashStr)(x)

#endif // !AOC_HASH
