#ifndef VFASTBST_128_H_INCLUDED
#define VFASTBST_128_H_INCLUDED

// insert-only binary search tree for 128-bit integers.
// uses reference-counted strings.
// exists specifically for the th programming language.

// stdlib includes.
#include "stddef.h"         // for NULL, size_t.
#include "stdint.h"         // integer types.
#include "stdlib.h"         // for calloc, free.
#include "string.h"         // for strcmp.

typedef void* vfastbst_128_objT;

typedef struct vfastbst_128_nodeS{
  uint32_t key[4];
  vfastbst_128_objT obj;
  struct vfastbst_128_nodeS* leaf[2];
} vfastbst_128_nodeT;

vfastbst_128_nodeT* vfastbst_128_node_init(const uint32_t key[4], const vfastbst_128_objT obj);

// all types terminated with T and not _t to be annoyingly POSIX-compliant. fuck you POSIX why'd you do this???
typedef struct{ vfastbst_128_nodeT* node; } vfastbst_128T;
#define VFASTBST_128_INIT ((vfastbst_128T){ .node = NULL} )

void vfastbst_128_destroy(vfastbst_128T* const restrict bst);

void vfastbst_128_put(vfastbst_128T* const restrict bst, const uint32_t key[4], const vfastbst_128_objT obj);

// returns ptr to where element would go (in which case *result == NULL), or to where element is if it exists within the tree.
vfastbst_128_nodeT** vfastbst_128_put_half(vfastbst_128T* const restrict bst, const uint32_t key[4]);

vfastbst_128_objT vfastbst_128_search(const vfastbst_128T* const restrict bst, const uint32_t key[4]);

#endif

# ifdef VFASTBST_IMPLEMENTATION

vfastbst_128_nodeT* vfastbst_128_node_init(const uint32_t key[4], const vfastbst_128_objT obj){
  vfastbst_128_nodeT* const restrict node = calloc(1, sizeof(*node));
  node->key[0] = key[0];
  node->key[1] = key[1];
  node->key[2] = key[2];
  node->key[3] = key[3];
  node->obj = obj;

  return node;
}

static void vfastbst_128_node_destroy(vfastbst_128_nodeT* const restrict node){
  if(node->leaf[0]) vfastbst_128_node_destroy(node->leaf[0]);
  if(node->leaf[1]) vfastbst_128_node_destroy(node->leaf[1]);
  free(node);
}

void vfastbst_128_destroy(vfastbst_128T* const restrict bst){
  if(bst->node) vfastbst_128_node_destroy(bst->node);
}

void vfastbst_128_put(vfastbst_128T* const restrict bst, const uint32_t key[4], const vfastbst_128_objT obj){
// inserts if tree is empty.
  vfastbst_128_nodeT* restrict node = bst->node;
  if(!node){
    bst->node = vfastbst_128_node_init(key, obj);
    return;
  }

  while(1){
    printf("%lu %lu\n", node->key, key);
    const int r =
      node->key[3] - key[3]? node->key[3] - key[3]:
      node->key[2] - key[2]? node->key[2] - key[2]:
      node->key[1] - key[1]? node->key[1] - key[1]:
      node->key[0] - key[0]? node->key[0] - key[0]: 0;
    if(!r)
      return;
    const size_t ch_pick = r>0;

    if(node->leaf[ch_pick])
      node = node->leaf[ch_pick];
    else{
      node->leaf[ch_pick] = vfastbst_128_node_init(key, obj);
      return;
    }
  }
}

vfastbst_128_nodeT** vfastbst_128_put_half(vfastbst_128T* const restrict bst, const uint32_t key[4]){
  vfastbst_128_nodeT *node = bst->node, **father = &bst->node;
  if(!node)
    return father;

  while(1){
    const int r =
      node->key[3] - key[3]? node->key[3] - key[3]:
      node->key[2] - key[2]? node->key[2] - key[2]:
      node->key[1] - key[1]? node->key[1] - key[1]:
      node->key[0] - key[0]? node->key[0] - key[0]: 0;
    if(!r)
      return father;
    const size_t ch_pick = r>0;

    if(node->leaf[ch_pick]){
      father = &node->leaf[ch_pick];
      node = node->leaf[ch_pick];
    }
    else
      return &node->leaf[ch_pick];
  }
}

vfastbst_128_objT vfastbst_128_search(const vfastbst_128T* const restrict bst, const uint32_t key[4]){
// inserts if tree is empty.
  vfastbst_128_nodeT* restrict node = bst->node;
  if(!node) return 0;

  while(1){
    const int r =
      node->key[3] - key[3]? node->key[3] - key[3]:
      node->key[2] - key[2]? node->key[2] - key[2]:
      node->key[1] - key[1]? node->key[1] - key[1]:
      node->key[0] - key[0]? node->key[0] - key[0]: 0;
    if(!r)
      return node->obj;
    const size_t ch_pick = r>0;

    if(node->leaf[ch_pick])
      node = node->leaf[ch_pick];
    else
      return 0;
  }
}

#endif
