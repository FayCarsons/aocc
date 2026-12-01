#include "str.h"
#include "vector.c"

#define MAP_NAME IntMap
#define MAP_KEY u32
#define MAP_VALUE u32
#include "map.c"

const unsigned char *testInput = "57 \
57 \
55 \
57 \
76 \
78 \
57 \
45 \
43 \
78 \
43 \
76 \
43 \
78 \
57 \
45 \
57 \
76 \
43 \
43 \
76";

Vector(u32) getNumbers() {
  String input = String_mk(testInput, strlen((const char *)testInput));

  Vector(String) lines = String_splitOnChar(&input, '\n');
  Vector(String) snums = Vector_map(&lines, String, String_trim);
  Vector(u32) nums = Vector_map(&snums, u32, String_toInt);

  return nums;
}

IntMap incFrequency(IntMap acc, u32 num) {
  u32 *entry = IntMap_lookup(&acc, num);

  if (entry) {
    IntMap_add(&acc, num, (*entry) + 1);
  } else {
    IntMap_add(&acc, num, 1);
  }

  return acc;
}

IntMap frequencies(Vector(u32) * nums) {
  IntMap acc = IntMap_mk();

  return Vector_fold(nums, acc, incFrequency);
}

u32 solve() {
  Vector(u32) numbers = getNumbers();
  IntMap freqs = frequencies(&numbers);
  Vector(u32) orderedFreqs = IntMap_keys(&freqs);

  u32 last = Vector_pop(&orderedFreqs);
  u32 second = Vector_pop(&orderedFreqs);
  u32 third = Vector_pop(&orderedFreqs);

  return last + second + third;
}
