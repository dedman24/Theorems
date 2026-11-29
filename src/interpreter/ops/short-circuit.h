#ifndef TH_INTERPRETER_OPS_SHORT_CIRCUIT_H_INCLUDED
#define TH_INTERPRETER_OPS_SHORT_CIRCUIT_H_INCLUDED

// short-circuiting `&&`, `||`, `^^` ops.

#include "../ctx.h"                     // ast, ctx stuff.
#include "typecheck.h"                  // typechecking ops.


static th_variableT* th_op__andl(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }

  {
    th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err);
    if(!v0) return NULL;
    if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, v0->type)){
      th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0->type, th_typevar(TH_TYPE__BOOLEAN));
      return NULL;
    }
    const bool truthy = v0->internal.boolean;
    if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(!truthy) return th_variable__false;
  }
  {
    th_variableT *const v1 = th_interpret(node->data._binary.s1, variables, path, err);
    if(!v1) return NULL;
    if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, v1->type)){
      th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v1->type, th_typevar(TH_TYPE__BOOLEAN));
      return NULL;
    }
    const bool truthy = v1->internal.boolean;
    if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    if(!truthy) return th_variable__false;
  }

  return th_variable__true;
}

static th_variableT* th_op__orl(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }

  {
    th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err);
    if(!v0) return NULL;
    if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, v0->type)){
      th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0->type, th_typevar(TH_TYPE__BOOLEAN));
      return NULL;
    }
    const bool truthy = v0->internal.boolean;
    if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(truthy) return th_variable__true;
  }
  {
    th_variableT *const v1 = th_interpret(node->data._binary.s1, variables, path, err);
    if(!v1) return NULL;
    if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, v1->type)){
      th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v1->type, th_typevar(TH_TYPE__BOOLEAN));
      return NULL;
    }
    const bool truthy = v1->internal.boolean;
    if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    if(truthy) return th_variable__true;
  }

  return th_variable__false;
}

// xorl cannot perform short-circuiting.
static th_variableT* th_op__xorl(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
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
  if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, v0->type)){
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0->type, th_typevar(TH_TYPE__BOOLEAN));
    return NULL;
  }
  if(!th_typecheck_top_lvl_is(TH_TYPE__BOOLEAN, v1->type)){
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v1->type, th_typevar(TH_TYPE__BOOLEAN));
    return NULL;
  }
  const bool truthy = v0->internal.boolean ^ v1->internal.boolean;
  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return truthy? th_variable__true: th_variable__false;
}


#endif
