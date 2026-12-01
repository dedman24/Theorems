#ifndef TH_INTERPRETER_OPS_DECL_H_INCLUDED
#define TH_INTERPRETER_OPS_DECL_H_INCLUDED

// declaration handling.

#include "../ctx.h"                     // ast, ctx stuff.
#include "../../common/_common.h"       // variableT & more.

static th_variableT* th_op__declaration_result(
  const th_astT* const restrict node, const size_t idx, th_variableT* const type,
  th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
){
  return node->data._declaration.expr[idx]? th_interpret(node->data._declaration.expr[idx], variables, path, err): NULL;
}

static th_variableT* th_op__declaration(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__DECLARATION){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__DECLARATION);
    return NULL;
  }

  const size_t c_decl = vfastarr_elcnt(node->data._declaration.vars, sizeof(*node->data._declaration.vars));
  for(size_t i = 0; i < c_decl; i++){
    th_variableT* const declared = node->data._declaration.vars[i];
    th_variableT* const result = th_op__declaration_result(node, i, declared->type, variables, path, err);
// guaranteed to exist.

    if(node->data._declaration.expr[i]){
      th_variable_clone__internal(declared, result);
      if(result && result->state & TH_VARSTATE__FREEALL) th_variable_destroy(result);
    }
  }

  return NULL;
}

#endif
