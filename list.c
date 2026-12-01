#ifndef AOC_LIST
#define AOC_LIST

#include "prelude.h"

#define List(T)                                                                \
  struct List_##T {                                                            \
    T data;                                                                    \
    struct List_##T *tail;                                                     \
  }

#define List_nil(T) ((List(T) *)NULL)

#define List_cons(self, val)                                                   \
  __extension__({                                                              \
    typeof(self) lc_tail_ = (self);                                            \
    typeof(lc_tail_) lc_cell_ = malloc(sizeof *lc_cell_);                      \
    if (!lc_cell_)                                                             \
      die("List_cons");                                                        \
    lc_cell_->head = (val);                                                    \
    lc_cell_->tail = lc_tail_;                                                 \
    lc_cell_;                                                                  \
  })

#define List_singleton(T, val) List_cons(List_nil(T), val)

#define List_isEmpty(self) (!(self))

#define List_nth(self, n)                                                      \
  __extension__({                                                              \
    typeof(self) ln_xs_ = (self);                                              \
    for (usize ln_i_ = (n); ln_xs_ && ln_i_; --ln_i_)                          \
      ln_xs_ = ln_xs_->tail;                                                   \
    ln_xs_ ? &ln_xs_->head : NULL;                                             \
  })

#endif /* ifndef AOC_LIST */
