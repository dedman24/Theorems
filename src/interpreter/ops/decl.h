#ifndef TH_INTERPRETER_OPS_DECL_H_INCLUDED
#define TH_INTERPRETER_OPS_DECL_H_INCLUDED

// declaration handling.

#include "_include.h"                     // ast, ctx stuff.
#include "../../common/_common.h"       // variableT & more.

static th_variableT* th_op__declaration(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  th_variableT* const result = node->data._declaration.expr? th_normalise(node->data._declaration.expr, variables, path, err): NULL;

  if(node->data._declaration.expr){
    th_variable_clone__internal(node->data._declaration.var, result);
    if(result && result->state & TH_VARSTATE__FREEALL) th_variable_destroy(result);
  }

  return NULL;
}

#endif
