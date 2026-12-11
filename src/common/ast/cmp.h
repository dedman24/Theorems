#ifndef TH_COMMON_AST_CMP_H_INCLUDED
#define TH_COMMON_AST_CMP_H_INCLUDED

#include "ast.h"
#include "../tok.h"

// stdlib includes.
#include "stdio.h"
#include "stdbool.h"

// when are two types equal?
// this algorithm for equality can be flawed if normalisation of types isn't implemented carefully.

// compares two abstract syntax trees that represent types.
// the only AST types that can be present are therefore ID and FUNCALL; the rest is normalised.
// returns 0 if the two are equal, a positive number if s0 > s1, a negative one if s0 < s1.
// this all according to some arbitrary notion of equality, since there are multiple ways that an AST can be 'greater' than another.
static int th_ast_type_cmp__single(const th_astT* const s0, const th_astT* const s1){
  if(s0->type != s1->type) return s0->type - s1->type;
  if(s0->op   != s1->op)   return s0->op   - s1->op;

  switch(s0->type){
    case TH_AST__ID:
      return s0->data.id - s1->data.id;
    case TH_AST__UNARY:
      return th_ast_type_cmp__single(s0->data._unary.src, s1->data._unary.src);
    case TH_AST__BINARY:
      const int c0 = th_ast_type_cmp__single(s0->data._binary.s0, s1->data._binary.s0);
      if(c0) return c0;
      return th_ast_type_cmp__single(s0->data._binary.s1, s1->data._binary.s1);
    case TH_AST__FUNCALL:
      const int c_fun = th_ast_type_cmp__single(s0->data._funcall.fun, s1->data._funcall.fun);
      if(c_fun) return c_fun;
      return th_ast_type_cmp__single(s0->data._funcall.arg, s1->data._funcall.arg);
    default:
      fprintf(stdout, "ERROR: unreachable option in AST reached.\n");
      return 0;
  }
}

// returns 0 if the two are equal, a positive number if s0 > s1, a negative one if s0 < s1.
// this all according to some arbitrary notion of equality, since there are multiple ways that an AST can be 'greater' than another.
static int th_ast_type_cmp__double(const th_astT* id0[2], const th_astT* id1[2]){
  const int c0 = th_ast_type_cmp__single(id0[0], id1[0]);
  if(c0) return c0;
  return th_ast_type_cmp__single(id0[1], id1[1]);
}


typedef struct th_ast_ubstS{
  struct th_ast_ubstS* leaves[2];
  const th_astT* id;
  th_variableT* rtype; 
  th_nameT fun;
} th_ast_ubstT;

static th_ast_ubstT* th_ast_ubst__init(const th_astT* const restrict id, th_variableT* const restrict rtype, const th_nameT fun){
  th_ast_ubstT* const restrict node = malloc(sizeof *node);

  node->leaves[0] = NULL;
  node->leaves[1] = NULL;
  node->rtype = rtype;
  node->fun = fun;
  node->id = id;

  return node;
}

static void th_ast_ubst_destroy(th_ast_ubstT* const restrict node){
  if(!node) return;
  if(node->leaves[0]) th_ast_ubst_destroy(node->leaves[0]);
  if(node->leaves[1]) th_ast_ubst_destroy(node->leaves[1]);
  free(node);
}

// `entry` holds entry to insert to, which is just a ptr to a th_ast_ubstT*.
// returns `true` if insert was successful, `false` otherwise.
static bool th_ast_ubst_insert(th_ast_ubstT** const restrict entry, const th_astT* const id, th_variableT* const restrict rtype, const th_nameT fun){
  if(!*entry){
    *entry = th_ast_ubst__init(id, rtype, fun);
    return true;
  }

  th_ast_ubstT* curr = *entry;
  while(1){
    const int comparison = th_ast_type_cmp__single(curr->id, id);
    if(!comparison) return false;
    if(!curr->leaves[comparison]){
      curr->leaves[comparison] = th_ast_ubst__init(id, rtype, fun);
      return true;
    }
    else
      curr = curr->leaves[comparison];
  }
}

// returns return type of operator if `id` is held within the bst pointed at by `entry`, `NULL` otherwise.
static th_variableT* th_ast_ubst_search_rtype(th_ast_ubstT* restrict entry, const th_astT* const id){
  if(!entry) return false;

  while(1){
    const int comparison = th_ast_type_cmp__single(entry->id, id);
    if(!comparison) return entry->rtype;
    if(!entry->leaves[comparison]) return NULL;
    else entry = entry->leaves[comparison];
  }
}


typedef struct th_ast_bbstS{
  struct th_ast_bbstS* leaves[2];
  const th_astT* id[2];
  th_variableT* rtype; 
  th_nameT fun;
} th_ast_bbstT;

static th_ast_bbstT* th_ast_bbst__init(const th_astT* id[2], th_variableT* const restrict rtype, const th_nameT fun){
  th_ast_bbstT* const restrict node = malloc(sizeof *node);

  node->leaves[0] = NULL;
  node->leaves[1] = NULL;
  node->id[0] = id[0];
  node->id[1] = id[1];
  node->rtype = rtype;
  node->fun = fun;

  return node;
}

static void th_ast_bbst_destroy(th_ast_bbstT* const restrict node){
  if(!node) return;
  if(node->leaves[0]) th_ast_bbst_destroy(node->leaves[0]);
  if(node->leaves[1]) th_ast_bbst_destroy(node->leaves[1]);
  free(node);
}

// `entry` holds entry to insert to, which is just a ptr to a th_ast_bbstT*.
// returns `true` if insert was successful, `false` otherwise.
static bool th_ast_bbst_insert(th_ast_bbstT** const restrict entry, const th_astT* id[2], th_variableT* const restrict rtype, const th_nameT fun){
  if(!*entry){
    *entry = th_ast_bbst__init(id, rtype, fun);
    return true;
  }

  th_ast_bbstT* curr = *entry;
  while(1){
    const int comparison = th_ast_type_cmp__double(curr->id, id);
    if(!comparison) return false;
    if(!curr->leaves[comparison]){
      curr->leaves[comparison] = th_ast_bbst__init(id, rtype, fun);
      return true;
    }
    else
      curr = curr->leaves[comparison];
  }
}

// returns return type of operator if `id` is held within the bst pointed at by `entry`, `NULL` otherwise.
static th_variableT* th_ast_bbst_search_rtype(th_ast_bbstT* restrict entry, const th_astT* id[2]){
  if(!entry) return false;

  while(1){
    const int comparison = th_ast_type_cmp__double(entry->id, id);
    if(!comparison) return entry->rtype;
    if(!entry->leaves[comparison]) return NULL;
    else entry = entry->leaves[comparison];
  }
}

#endif
