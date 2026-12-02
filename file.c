#ifndef AOC_FILE
#define AOC_FILE

#include "str.h"
#include <stdio.h>

String File_readToString(const String *path) {
  Char pathBuf[path->len + 1];
  const char *cpath =
      (const char *)String_toCStr(path, pathBuf, sizeof pathBuf);

  FILE *file = fopen(cpath, "rb");
  if (!file)
    die("fopen");

  if (fseek(file, 0, SEEK_END) != 0)
    die("fseek");
  long length = ftell(file);
  if (length < 0)
    die("ftell");
  rewind(file);

  Char *contents = malloc((usize)length + 1);
  if (!contents)
    die("malloc");

  if (fread(contents, 1, (usize)length, file) != (usize)length)
    die("fread");
  fclose(file);

  contents[length] = '\0';
  return String_mk(contents, (usize)length);
}

#endif /* ifndef AOC_FILE */
