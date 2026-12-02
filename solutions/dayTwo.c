#pragma once

#include "file.c"
#include "ordering.h"
#include "prelude.h"
#include "str.h"
#include "vector.c"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define MAP_NAME IntMap
#define MAP_KEY u8
#define MAP_VALUE u8
#include "map.c"

#define COLORS 6

// const char testInput[] = "roygbv";
// #define EXPECTED 11

// const char testInput[] = "vbgyor";
// #define EXPECTED 30

// const char testInput[] = "vvvvvv";
// #define EXPECTED 35

void showChar(FILE *stream, const Char *c) { fprintf(stream, "%c", *c); }

u8 Color_parse(const Char *c) {
  switch (*c) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default: {
    printf("Unknown char 0x%02x ('%c')\n", *c, *c);
    exit(EXIT_FAILURE);
  }
  }
}

static inline u8 Color_dist(u8 from, u8 to) {
  return (u8)((to - from + (COLORS - 1)) % COLORS + 1);
}

static inline u8 Color_negate(u8 self) { return (u8)(COLORS - self) % COLORS; }

static int cmpColorOnNegate(const void *a, const void *b) {
  return (int)cmp(Color_negate(*(const u8 *)a), Color_negate(*(const u8 *)b));
}

String getInput() {
  const char fpaths[] = "solutions/dayTwo.txt";
  String path = String_mk((const Char *)fpaths, strlen(fpaths));

  String content = File_readToString(&path);
  printf("content:\n%s\n", content.data);

  return String_trim(&content);
}

typedef struct {
  usize steps;
  u8 current;
} Acc;

Acc Acc_step(Acc self, u8 next) {
  return (Acc){self.steps + Color_dist(self.current, next), next};
}

usize solvePart1() {
  String input = getInput();
  printf("input:\n%s\n", input.data);

  Vector(Char) chars = String_toVec(&input);

  printf("chars\n");
  Vector_showWith(&chars, showChar);

  Vector(u8) nums = Vector_map(&chars, u8, Color_parse);

  printf("nums\n");
  Vector_show(&nums);

  Acc acc = (Acc){0, 0};
  Acc result = Vector_fold(&nums, acc, Acc_step);

  return result.steps;
}

usize solvePart2() {
  String input = getInput();
  printf("input:\n%s\n", input.data);

  Vector(Char) chars = String_toVec(&input);

  printf("chars\n");
  Vector_showWith(&chars, showChar);

  Vector(u8) nums = Vector_map(&chars, u8, Color_parse);
  Vector_sort(&nums, cmpColorOnNegate);

  printf("nums\n");
  Vector_show(&nums);

  Acc acc = (Acc){0, 0};
  Acc result = Vector_fold(&nums, acc, Acc_step);

  return result.steps;
}
