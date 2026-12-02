#ifndef AOC_ALLOCATOR
#define AOC_ALLOCATOR

#include "prelude.h"
#include <stdlib.h>

typedef struct {
  void *(*alloc)(void *self, usize size, usize align);
  void (*dealloc)(void *self, void *ptr, usize size);
} Allocator;

static void *Allocator_systemAlloc(void *, usize size, usize align) {
  return aligned_alloc(align, (size + align - 1) & ~(align - 1));
}

static void Allocator_systemDealloc(void *, void *ptr, usize size) {
  ignore(size);

  free(ptr);
}

static Allocator Allocator_system = {Allocator_systemAlloc,
                                     Allocator_systemDealloc};

// Weak so every translation unit including this header shares one definition.
__attribute__((weak)) thread_local Allocator *Allocator_current = nullptr;

static inline Allocator *Allocator_get(void) {
  return Allocator_current ? Allocator_current : &Allocator_system;
}

static inline void *Allocator_alloc(usize size, usize align) {
  Allocator *self = Allocator_get();
  return self->alloc(self, size, align);
}

typedef struct {
  Allocator *prev;
  bool once;
} AllocatorScope;

static inline void Allocator_restore(AllocatorScope *scope) {
  Allocator_current = scope->prev;
}

static inline AllocatorScope Allocator_enter(Allocator *next) {
  AllocatorScope scope = {Allocator_current, true};
  Allocator_current = next;
  return scope;
}

// cleanup restores the previous allocator on break, return, and goto too.
#define withAllocator(a)                                                       \
  for (AllocatorScope aw_scope_                                                \
       __attribute__((cleanup(Allocator_restore))) = Allocator_enter(a);       \
       aw_scope_.once; aw_scope_.once = false)

#endif // !AOC_ALLOCATOR
