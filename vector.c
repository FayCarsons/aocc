#ifndef AOC_VECTOR
#define AOC_VECTOR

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
    auto vp_self_ = (self);                                                    \
    vp_self_->data[--vp_self_->len];                                           \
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

#endif /* ifndef AOC_VECTOR */
