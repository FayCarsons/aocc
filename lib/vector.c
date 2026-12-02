#pragma once

#include "ordering.h"
#include "prelude.h"
#include <stdio.h>
#include <stdlib.h>

#define VECTOR_DEFAULT_CAPACITY 1024

#define Vector(T) Vector_(T)
#define Vector_(T)                                                             \
  struct Vector_##T {                                                          \
    T *data;                                                                   \
    usize capacity, len;                                                       \
  }

static inline void *mkVectorData(usize size) {
  void *data = malloc(size);

  if (!data) {
    printf("Failed to allocate vector of size %zu", size);
    exit(EXIT_FAILURE);
  }

  return data;
}

#define Vector_withCapacity(T, Capacity)                                       \
  {mkVectorData((Capacity) * sizeof(T)), (Capacity), 0}

#define Vector_mk(T) Vector_withCapacity(T, VECTOR_DEFAULT_CAPACITY)

#define Vector_push(self, val)                                                 \
  __extension__({                                                              \
    auto vp_self_ = (self);                                                    \
                                                                               \
    if (vp_self_->len >= vp_self_->capacity) {                                 \
      usize vp_cap_ = vp_self_->capacity ? vp_self_->capacity * 2              \
                                         : VECTOR_DEFAULT_CAPACITY;            \
      void *vp_tmp_ =                                                          \
          realloc(vp_self_->data, vp_cap_ * sizeof(*vp_self_->data));          \
                                                                               \
      if (!vp_tmp_)                                                            \
        die("realloc");                                                        \
                                                                               \
      vp_self_->data = vp_tmp_;                                                \
      vp_self_->capacity = vp_cap_;                                            \
    }                                                                          \
                                                                               \
    vp_self_->data[vp_self_->len++] = (val);                                   \
  })

#define Vector_pop(self)                                                       \
  __extension__({                                                              \
    if (!Vector_isEmpty(self)) {                                               \
      auto vp_self_ = (self);                                                  \
      vp_self_->data[--vp_self_->len];                                         \
    } else {                                                                   \
      nullptr;                                                                 \
    }                                                                          \
  })

#define Vector_map(self, U, f)                                                 \
  __extension__({                                                              \
    auto vm_self_ = (self);                                                    \
    Vector(U) vm_new_ = {mkVectorData(vm_self_->capacity * sizeof(U)),         \
                         vm_self_->capacity, vm_self_->len};                   \
    for (usize vm_i_ = 0; vm_i_ < vm_self_->len; ++vm_i_) {                    \
      vm_new_.data[vm_i_] = (f)(&vm_self_->data[vm_i_]);                       \
    }                                                                          \
    vm_new_;                                                                   \
  })

#define Vector_mapInPlace(self, f)                                             \
  __extension__({                                                              \
    auto vm_self_ = (self);                                                    \
    for (usize vm_i_ = 0; vm_i_ < vm_self_->len; ++vm_i_) {                    \
      vm_self_->data[vm_i_] = (f)(vm_self_->data[vm_i_]);                      \
    }                                                                          \
  })

#define Vector_fold(self, init, f)                                             \
  __extension__({                                                              \
    auto vf_self_ = (self);                                                    \
    auto vf_acc_ = (init);                                                     \
    for (usize vf_i_ = 0; vf_i_ < vf_self_->len; ++vf_i_) {                    \
      vf_acc_ = (f)(vf_acc_, vf_self_->data[vf_i_]);                           \
    }                                                                          \
    vf_acc_;                                                                   \
  })

#define Vector_isEmpty(self) ((self)->len == 0)

#define Vector_sort(self, cmp)                                                 \
  qsort((self)->data, (self)->len, sizeof *(self)->data, cmp)

// Element printers for Vector_show. Each takes a pointer to one element, which
// is also the shape a custom printer for Vector_showWith must have:
//   void showFoo(FILE *stream, const Foo *x);
#define AOC_VECTOR_SHOW(name, T, fmt)                                          \
  static inline void name(FILE *stream, const T *x) {                          \
    fprintf(stream, fmt, *x);                                                  \
  }

// Typedefs so `const T *` means "pointer to const char *", not `const char **`.
typedef char *Vector_Str_;
typedef const char *Vector_ConstStr_;

static inline void Vector_showBool_(FILE *stream, const bool *x) {
  fputs(*x ? "true" : "false", stream);
}

AOC_VECTOR_SHOW(Vector_showChar_, char, "'%c'")
AOC_VECTOR_SHOW(Vector_showSChar_, signed char, "%hhd")
AOC_VECTOR_SHOW(Vector_showUChar_, unsigned char, "%hhu")
AOC_VECTOR_SHOW(Vector_showShort_, short, "%hd")
AOC_VECTOR_SHOW(Vector_showUShort_, unsigned short, "%hu")
AOC_VECTOR_SHOW(Vector_showInt_, int, "%d")
AOC_VECTOR_SHOW(Vector_showUInt_, unsigned int, "%u")
AOC_VECTOR_SHOW(Vector_showLong_, long, "%ld")
AOC_VECTOR_SHOW(Vector_showULong_, unsigned long, "%lu")
AOC_VECTOR_SHOW(Vector_showLLong_, long long, "%lld")
AOC_VECTOR_SHOW(Vector_showULLong_, unsigned long long, "%llu")
AOC_VECTOR_SHOW(Vector_showFloat_, float, "%g")
AOC_VECTOR_SHOW(Vector_showDouble_, double, "%g")
AOC_VECTOR_SHOW(Vector_showLDouble_, long double, "%Lg")
AOC_VECTOR_SHOW(Vector_showStr_, Vector_Str_, "\"%s\"")
AOC_VECTOR_SHOW(Vector_showConstStr_, Vector_ConstStr_, "\"%s\"")

// Picks an element printer from the element type, like cmp() and hash() do.
// _Generic doesn't evaluate `self`, so this has no side effects. An element
// type not listed here is a compile error; use Vector_showWith for it.
#define Vector_elemShower_(self)                                               \
  _Generic(*(self)->data,                                                      \
      bool: Vector_showBool_,                                                  \
      char: Vector_showChar_,                                                  \
      signed char: Vector_showSChar_,                                          \
      unsigned char: Vector_showUChar_,                                        \
      short: Vector_showShort_,                                                \
      unsigned short: Vector_showUShort_,                                      \
      int: Vector_showInt_,                                                    \
      unsigned int: Vector_showUInt_,                                          \
      long: Vector_showLong_,                                                  \
      unsigned long: Vector_showULong_,                                        \
      long long: Vector_showLLong_,                                            \
      unsigned long long: Vector_showULLong_,                                  \
      float: Vector_showFloat_,                                                \
      double: Vector_showDouble_,                                              \
      long double: Vector_showLDouble_,                                        \
      char *: Vector_showStr_,                                                 \
      const char *: Vector_showConstStr_)

// Prints `[a, b, c]` and a newline, calling f(stream, &element) for each one.
#define Vector_fshowWith(stream, self, f)                                      \
  __extension__({                                                              \
    FILE *vs_stream_ = (stream);                                               \
    auto vs_self_ = (self);                                                    \
                                                                               \
    fputc('[', vs_stream_);                                                    \
    for (usize vs_i_ = 0; vs_i_ < vs_self_->len; ++vs_i_) {                    \
      if (vs_i_ > 0)                                                           \
        fputs(", ", vs_stream_);                                               \
      (f)(vs_stream_, &vs_self_->data[vs_i_]);                                 \
    }                                                                          \
    fputs("]\n", vs_stream_);                                                  \
  })

#define Vector_fshow(stream, self)                                             \
  Vector_fshowWith(stream, self, Vector_elemShower_(self))

#define Vector_showWith(self, f) Vector_fshowWith(stdout, self, f)

#define Vector_show(self) Vector_fshow(stdout, self)
