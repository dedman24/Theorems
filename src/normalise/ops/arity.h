#ifndef TH_NORMALISE_OPS_ARITY_H_INCLUDED
#define TH_NORMALISE_OPS_ARITY_H_INCLUDED

#include "_includes.h"

static th_variableT* th_normalise_unary(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const src = th_normalise__backend(node->data._unary.src, variables, path, err);
  if(!src) return NULL;
  th_variableT* const restrict fun = th_ast_ubst_search(variables->u_ops[th_variable_ctx_u_ops_idx(node->op)], src->type->internal);
// call function... how??? lol idk.

  if(src->state & TH_VARSTATE__FREEALL) th_variable_destroy(src);

  return NULL;
}

static th_variableT* th_normalise_binary(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const s0 = th_normalise__backend(node->data._binary.s0, variables, path, err);
  if(!s0) return NULL;
  th_variableT* const s1 = th_normalise__backend(node->data._binary.s0, variables, path, err);
  if(!s1){
    if(s0->state & TH_VARSTATE__FREEALL) th_variable_destroy(s0);
    return NULL;
  }

  th_variableT* const restrict fun = th_ast_bbst_search(
    variables->b_ops[th_variable_ctx_u_ops_idx(node->op)],
    (const th_astT*[]){s0->type->internal, s1->type->internal}
  );
// call function... how??? lol idk.

  if(s0->state & TH_VARSTATE__FREEALL) th_variable_destroy(s0);
  if(s1->state & TH_VARSTATE__FREEALL) th_variable_destroy(s1);

  return NULL;
}

#endif
