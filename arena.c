#ifndef AOC_ARENA
#define AOC_ARENA

#include "prelude.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AOC_ARENA_INITIAL_SIZE 1024 * 1024

typedef struct {
  unsigned char *mem;
  const usize size;
  usize top;
} Arena;

Arena mkArena(usize *maybeSize) {
  usize size = maybeSize == nullptr ? AOC_ARENA_INITIAL_SIZE : *maybeSize;
  unsigned char *mem = malloc(size);

  if (mem == nullptr) {
    printf("Failed to allocate arena");
    exit(EXIT_FAILURE);
  }

  return (Arena){mem, size, .top = 0};
}

void *Arena_alloc(Arena *self, usize size, usize align) {
  usize aligned = (self->top + align - 1) & ~(align - 1);

  if (aligned + size >= self->size)
    return nullptr;
  else {
    unsigned char *ptr = self->mem;
    self->top = aligned + size;
    return ptr;
  }
}

static bool Arena_isTop(Arena *self, void *ptr, usize size) {
  return (const unsigned char *)ptr + size == self->mem + self->top;
}

void Arena_dealloc(Arena *self, void *ptr, usize size) {
  // If this block is the top block, free it
  if (Arena_isTop(self, ptr, size))
    self->top = (const unsigned char *)ptr - self->mem;

  // otherwise do nothing
  else
    return;
}

void Arena_clear(Arena *self) { self->top = 0; }

void Arena_clearZeroed(Arena *self) {
  memset((void *)self->mem, 0, self->size);
  Arena_clear(self);
}

#endif /* ifndef AOC_ARENA */
