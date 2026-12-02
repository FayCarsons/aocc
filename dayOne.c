#include "ordering.h"
#include "str.h"
#include "vector.c"

#define MAP_NAME IntMap
#define MAP_KEY u32
#define MAP_VALUE u32
#include "map.c"

const char *testInput = "57\n"
                        "57\n"
                        "55\n"
                        "57\n"
                        "76\n"
                        "78\n"
                        "57\n"
                        "45\n"
                        "43\n"
                        "78\n"
                        "43\n"
                        "76\n"
                        "43\n"
                        "78\n"
                        "57\n"
                        "45\n"
                        "57\n"
                        "76\n"
                        "43\n"
                        "43\n"
                        "76\n";

static inline Vector(u32) getNumbers() {
  String input = String_mk((const unsigned char *)testInput, strlen(testInput));

  Vector(String) lines = String_splitOnChar(&input, '\n');
  Vector(u32) nums = Vector_map(&lines, u32, String_toInt);

  return nums;
}

static inline IntMap incFrequency(IntMap acc, u32 num) {
  u32 *entry = IntMap_lookup(&acc, num);

  if (entry) {
    IntMap_add(&acc, num, (*entry) + 1);
  } else {
    IntMap_add(&acc, num, 1);
  }

  return acc;
}

static inline IntMap frequencies(Vector(u32) * nums) {
  IntMap acc = IntMap_mk();

  return Vector_fold(nums, acc, incFrequency);
}

static inline int u32Cmp(const void *a, const void *b) {
  u32 da = *(const u32 *)a, db = *(const u32 *)b;
  return (int)cmp(da, db);
}

static inline u32 solve() {
  Vector(u32) numbers = getNumbers();
  Vector_show(&numbers);
  IntMap freqs = frequencies(&numbers);

  Vector(IntMap_Entry) orderedFreqs = IntMap_entries(&freqs);
  Vector(u32) values = Vector_map(&orderedFreqs, u32, IntMap_Entry_value);
  Vector_sort(&values, u32Cmp);

  usize end = values.len - 1;
  u32 first = values.data[end], second = values.data[end - 1],
      third = values.data[end - 2];

  Vector_show(&values);
  printf("first = %d\nsecond = %d\nthird = %d\n", first, second, third);

  return first * second * third;
}
