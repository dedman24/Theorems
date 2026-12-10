#ifndef TH_INTERPRETER_OPS_IF_H_INCLUDED
#define TH_INTERPRETER_OPS_IF_H_INCLUDED

// if statement handling (both normal and ternary if compile to the same token).

#include "_include.h"

static th_variableT* th_op__if(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  th_variableT* const condition = th_normalise(node->data._if.condition, variables, path, err);
  th_variableT* eval = th_normalise(
    condition->internal.b? node->data._if.success: node->data._if.failure,
    variables,
    path, err
  );
  return eval;
}

#endif
