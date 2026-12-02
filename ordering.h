#ifndef AOC_ORDERING
#define AOC_ORDERING

#include <math.h>
#include <string.h>

typedef enum { Less = -1, Equal = 0, Greater = 1 } Ordering;

static inline bool Ordering_lte(Ordering self) {
  return self == Less || self == Equal;
}

static inline bool Ordering_gte(Ordering self) {
  return self == Greater || self == Equal;
}

#define AOC_ORDERING_INT(name, T)                                              \
  static inline Ordering name(T a, T b) {                                      \
    return (Ordering)((a > b) - (a < b) + 1);                                  \
  }

// NaN sorts after every number and equal to itself, so sorting stays total.
#define AOC_ORDERING_FLOAT(name, T)                                            \
  static inline Ordering name(T a, T b) {                                      \
    bool aNan = isnan(a), bNan = isnan(b);                                     \
                                                                               \
    if (aNan || bNan)                                                          \
      return (Ordering)(aNan - bNan + 1);                                      \
                                                                               \
    return (Ordering)((a > b) - (a < b) + 1);                                  \
  }

AOC_ORDERING_INT(cmpBool, bool)
AOC_ORDERING_INT(cmpChar, char)
AOC_ORDERING_INT(cmpSChar, signed char)
AOC_ORDERING_INT(cmpUChar, unsigned char)
AOC_ORDERING_INT(cmpShort, short)
AOC_ORDERING_INT(cmpUShort, unsigned short)
AOC_ORDERING_INT(cmpInt, int)
AOC_ORDERING_INT(cmpUInt, unsigned int)
AOC_ORDERING_INT(cmpLong, long)
AOC_ORDERING_INT(cmpULong, unsigned long)
AOC_ORDERING_INT(cmpLLong, long long)
AOC_ORDERING_INT(cmpULLong, unsigned long long)
AOC_ORDERING_FLOAT(cmpFloat, float)
AOC_ORDERING_FLOAT(cmpDouble, double)
AOC_ORDERING_FLOAT(cmpLDouble, long double)

static inline Ordering cmpStr(const char *a, const char *b) {
  int r = strcmp(a, b);
  return (Ordering)((r > 0) - (r < 0) + 1);
}

#define cmp(a, b)                                                              \
  _Generic((a),                                                                \
      bool: cmpBool,                                                           \
      char: cmpChar,                                                           \
      signed char: cmpSChar,                                                   \
      unsigned char: cmpUChar,                                                 \
      short: cmpShort,                                                         \
      unsigned short: cmpUShort,                                               \
      int: cmpInt,                                                             \
      unsigned int: cmpUInt,                                                   \
      long: cmpLong,                                                           \
      unsigned long: cmpULong,                                                 \
      long long: cmpLLong,                                                     \
      unsigned long long: cmpULLong,                                           \
      float: cmpFloat,                                                         \
      double: cmpDouble,                                                       \
      long double: cmpLDouble,                                                 \
      char *: cmpStr,                                                          \
      const char *: cmpStr)(a, b)

#endif // !AOC_ORDERING
