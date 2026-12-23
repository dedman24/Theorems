#ifndef TH_NORMALISE_H_INCLUDED
#define TH_NORMALISE_H_INCLUDED

#include "ops/_ops.h"

// normalises AST node, returns variableT that can always be 'dropped'/silently ignored without calling a destructor.
static th_astT* th_normalise(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(node->cached_norm) return node->cached_norm;

  th_astT* result;
  switch(node->type){
    case TH_AST__ID: result = th_normalise_id(node, variables, path, err); break;
    case TH_AST__IF:
    case TH_AST__FOR:
    case TH_AST__UNARY: result = th_normalise_unary(node, variables, path, err); break;
    case TH_AST__BINARY: result = th_normalise_binary(node, variables, path, err); break;
    case TH_AST__PROGRAM:
    case TH_AST__DECLARATION:
  }

  node->cached_norm = th_ast_acquire(result);
  return result;
}


#endif
