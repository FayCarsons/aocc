#ifndef AOC_FILE
#define AOC_FILE

#include "str.h"
#include <stdio.h>

String File_readToString(const String *path) {
  usize capacity = path->len + 1;
  Char tempPathBuf[capacity];
  const Char *tempPath = String_toCStr(path, tempPathBuf, capacity);

  FILE *file = fopen((const char *)tempPath, nullptr);

  if (!file)
    die("read to string");

  fseek(file, 0, SEEK_END);
  usize length = ftell(file);

  unsigned char *contents = malloc(length + 1);
  if (!contents)
    die("allocate string memory");

  fread(contents, 1, length, file);
  contents[length] = (char)0;

  return String_mk(contents, length);
}

#endif /* ifndef AOC_FILE */
