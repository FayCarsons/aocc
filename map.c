#include <assert.h>
#ifndef MAP_NAME
#error "pls define MAP_NAME, MAP_KEY, MAP_VALUE owo"
#endif

#include "ordering.h"
#include "prelude.h"
#include "vector.c"

#define MAP_CAT_(a, b) a##_##b
#define MAP_CAT(a, b) MAP_CAT_(a, b)
#define MAP_FN(f) MAP_CAT(MAP_NAME, f)
#define MAP_NODE MAP_CAT(MAP_NAME, Node)

typedef struct MAP_NODE {
  MAP_KEY key;
  MAP_VALUE value;
  struct MAP_NODE *left, *right;
} MAP_NODE;

typedef struct {
  usize len;
  MAP_NODE *root;
} MAP_NAME;

typedef void (*MAP_FN(Iterator))(MAP_VALUE value);
typedef void (*MAP_FN(KeyedIterator))(MAP_KEY key, MAP_VALUE value);

static inline MAP_NAME MAP_FN(mk)() { return (MAP_NAME){0, NULL}; }

static inline MAP_VALUE *MAP_FN(lookup)(MAP_NAME *self, MAP_KEY key) {
  if (0 == self->len)
    return NULL;

  assert(self->root && "Map root should not be null if len > 0");

  MAP_NODE *curr = self->root;

  while (curr) {
    switch (cmp(key, curr->key)) {
    case Less: {
      curr = curr->left;
      break;
    }
    case Greater: {
      curr = curr->right;
      break;
    }
    case Equal:
      return &curr->value;
    }
  }

  return NULL;
}

#define NODE_SINGLETON MAP_CAT(MAP_NODE, singleton)

static inline MAP_NODE *NODE_SINGLETON(MAP_KEY key, MAP_VALUE value) {
  MAP_NODE *node = malloc(sizeof(MAP_NODE));

  if (!node)
    die("map node singleton");

  *node = (MAP_NODE){key, value, NULL, NULL};

  return node;
}

static inline void MAP_FN(add)(MAP_NAME *self, MAP_KEY key, MAP_VALUE value) {
  if (0 == self->len) {
    self->root = NODE_SINGLETON(key, value);
    self->len++;
  } else {
    MAP_NODE *curr = self->root;

    while (true) {
      switch (cmp(key, curr->key)) {
      case Less:
        if (curr->left) {
          curr = curr->left;
          break;
        } else {
          curr->left = NODE_SINGLETON(key, value);
          self->len++;
          return;
        }
      case Greater:
        if (curr->right) {
          curr = curr->right;
          break;
        } else {
          curr->right = NODE_SINGLETON(key, value);
          self->len++;
          return;
        }
      case Equal:
        curr->value = value;
        self->len++;
        return;
      }
    }
  }
}

static void MAP_FN(keysFrom)(MAP_NODE *n, Vector(MAP_KEY) * out) {
  if (n) {
    MAP_FN(keysFrom)(n->left, out);
    Vector_push(out, n->key);
    MAP_FN(keysFrom)(n->right, out);
  }
}
static inline Vector(MAP_KEY) MAP_FN(keys)(MAP_NAME *self) {
  if (self->len < 1 || !self->root)
    die("Empty map");

  Vector(MAP_KEY) acc = Vector_mk(MAP_KEY);

  MAP_FN(keysFrom)(self->root, &acc);

  return acc;
}

static inline MAP_NAME MAP_FN(singleton)(MAP_KEY key, MAP_VALUE value) {
  MAP_NAME self = MAP_FN(mk)();
  MAP_FN(add)(&self, key, value);
  return self;
}

#define MAP_FN(iterateKeyed)                                                   \
  (self, expression) do {                                                      \
    if (0 == self->len)                                                        \
      return;                                                                  \
                                                                               \
    Vector(MAP_NODE) stack = Vector_mk(MAP_NODE);                              \
    Vector_push(&stack, self->root);                                           \
                                                                               \
    while (!Vector_isEmpty(&stack)) {                                          \
      MAP_NODE *curr = Vector_pop(&stack);                                     \
                                                                               \
      f(curr->key, curr->value);                                               \
                                                                               \
      if (curr->left)                                                          \
        Vector_push(&stack, curr->left);                                       \
                                                                               \
      if (curr->right)                                                         \
        Vector_push(&stack, curr->right);                                      \
    }                                                                          \
  }

#undef MAP_NAME
#undef MAP_KEY
#undef MAP_VALUE
#undef MAP_CAT_
#undef MAP_CAT
#undef MAP_FN
#undef MAP_NODE
