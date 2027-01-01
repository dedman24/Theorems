#ifndef TH_NORMALISE_H_INCLUDED
#define TH_NORMALISE_H_INCLUDED

#include "ops/_ops.h"

// normalises AST node, returns variableT that can always be 'dropped'/silently ignored without calling a destructor.
static th_normalise_rT th_normalise__backend(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(th_normalise_r_populated(node->cached_norm))
    return th_normalise_r_clone(node->cached_norm);           // `clone` is necessary.

  th_normalise_rT result;
  switch(node->type){
    case TH_AST__ID: result = th_normalise_id(node, variables, path, err); break;
    case TH_AST__IF: result = th_normalise_if(node, variables, path, err); break;
    case TH_AST__FOR:
    case TH_AST__UNARY: result = th_normalise_unary(node, variables, path, err); break;
    case TH_AST__BINARY: result = th_normalise_binary(node, variables, path, err); break;
    case TH_AST__PROGRAM:
    case TH_AST__DECLARATION:
  }

  node->cached_norm = th_normalise_r_clone(result);
  return result;
}

static inline th_astT* th_normalise(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  return th_normalise__backend(node, variables, path, err).ast;
}


#endif
