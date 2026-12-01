#include "dayOne.c"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  ignore(argc);
  ignore(argv);

  u32 answer = solve();
  printf("%d\n", answer);
  return EXIT_SUCCESS;
}
