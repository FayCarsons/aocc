#include "dayOne.c"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  ignore(argc);
  ignore(argv);

  u32 answer = solvePart2();
  printf("answer = \n%d\n", answer);
  return EXIT_SUCCESS;
}
