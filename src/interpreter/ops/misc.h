#ifndef TH_INTERPRETER_OPS_MISC_H_INCLUDED
#define TH_INTERPRETER_OPS_MISC_H_INCLUDED

#include "../ctx.h"                     // ast, ctx stuff.
#include "../../common/_common.h"       // variableT & more.

static th_variableT* th_op__name(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__ID){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__ID);
    return NULL;
  }

  return th_variable_search(variables, node->data.id);
}

static th_variableT* th_op__comma(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }
  th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err),
                *const v1 = th_interpret(node->data._binary.s1, variables, path, err);
  if(!v0 || !v1){
    if(v0 && v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1 && v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return v0;
}

#endif
