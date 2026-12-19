#ifndef TH_NORMALISE_H_INCLUDED
#define TH_NORMALISE_H_INCLUDED

#include "ops/_ops.h"

// normalises node.
static th_variableT* th_normalise__backend(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(node->cached_norm) return node->cached_norm;

  th_variableT* result;
  switch(node->type){
    case TH_AST__ID: result = th_normalise_id(node, variables, path, err); break;
    case TH_AST__IF:
    case TH_AST__FOR:
    case TH_AST__UNARY: result = th_normalise_unary(node, variables, path, err); break;
    case TH_AST__BINARY: result = th_normalise_binary(node, variables, path, err); break;
    case TH_AST__PROGRAM:
    case TH_AST__DECLARATION:
  }

  node->cached_norm = result;
  return result;
}

// normalises AST node, returns variableT that can always be 'dropped'/silently ignored without calling a destructor.
static th_variableT* th_normalise(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const restrict result = th_normalise__backend(node, variables, path, err);
// if VARSTATE__FREEALL is set, we have to free the variable.
  if(result->state & TH_VARSTATE__FREEALL){
    vfastrht_put(variables->correspondences, th_variable_name(variables, NULL), result);
    result->state &= ~TH_VARSTATE__FREEALL;
  }

  return result;
}


#endif
