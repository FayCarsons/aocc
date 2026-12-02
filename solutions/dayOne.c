#include "file.c"
#include "ordering.h"
#include "str.h"
#include "vector.c"
#include <stdio.h>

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
  const char fpaths[] = "solutions/dayOne.txt";
  String path = String_mk((const Char *)fpaths, strlen(fpaths));
  String input = File_readToString(&path);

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

static inline int Entry_cmp(const void *a, const void *b) {
  IntMap_Entry da = *(const IntMap_Entry *)a, db = *(const IntMap_Entry *)b;
  return (int)cmp(da.value, db.value);
}

// static inline void showEntry(FILE *out, IntMap_Entry *entry) {
//   fprintf(out, "%d : %d", entry->key, entry->value);
// }

static inline Vector(u32) numsSortedByFreq() {
  Vector(u32) numbers = getNumbers();

  IntMap freqMap = frequencies(&numbers);
  Vector(IntMap_Entry) freqs = IntMap_entries(&freqMap);

  Vector_sort(&freqs, Entry_cmp);

  return Vector_map(&freqs, u32, IntMap_Entry_key);
}

static inline u32 solvePart1() {
  Vector(u32) nums = numsSortedByFreq();

  usize end = nums.len - 1;

  u32 first = nums.data[end], second = nums.data[end - 1],
      third = nums.data[end - 2];

  return first * second * third;
}

static inline u32 solvePart2() {
  Vector(u32) nums = numsSortedByFreq();

  u32 first = nums.data[0], second = nums.data[1], third = nums.data[2];

  return first * second * third;
}
