#ifndef TH_INTERPRETER_OPS_IF_H_INCLUDED
#define TH_INTERPRETER_OPS_IF_H_INCLUDED

// if statement handling (both normal and ternary if compile to the same token).

#include "../ctx.h"
#include "typecheck.h"

static th_variableT* th_op__if(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__IF){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }

  th_variableT* const condition = th_interpret(node->data._if.condition, variables, path, err);
  if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, condition->type)){
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, condition->type, th_typevar(TH_TYPE__BOOLEAN));
    return NULL;
  }
  th_variableT* eval = th_interpret(
    condition->internal.boolean? node->data._if.success: node->data._if.failure,
    variables,
    path, err
  );
  return eval;
}

#endif
