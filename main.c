#include "dayOne.c"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  ignore(argc);
  ignore(argv);

  printf("start");

  u32 answer = solve();
  printf("answer = \n%d\n", answer);
  return EXIT_SUCCESS;
}
