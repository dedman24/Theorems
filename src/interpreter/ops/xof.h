#ifndef TH_INTERPRETER_OPS_XOF_H_INCLUDED
#define TH_INTERPRETER_OPS_XOF_H_INCLUDED

// typeof, sizeof, countof unary operators.

#include "../ctx.h"

static th_variableT* th_op__typeof(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__UNARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__UNARY);
    return NULL;
  }

  th_variableT* const src = th_interpret(node->data._unary.src, variables, path, err);
  if(!src) return NULL;

  th_variableT* const type = th_variable_clone(src->type, TH_VARSTATE__RVALUE | TH_VARSTATE__FREEALL);
  if(src->state & TH_VARSTATE__FREEALL) th_variable_destroy(src);

  return type;
}

#endif
