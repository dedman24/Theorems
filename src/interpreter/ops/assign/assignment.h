#ifndef TH_INTERPRETER_OPS_ASSIGNMENT_H_INCLUDED
#define TH_INTERPRETER_OPS_ASSIGNMENT_H_INCLUDED

// arithmetic th ops.

#include "../../ctx.h"                   // ast, ctx stuff.
#include "../typecheck.h"                // typechecking ops.
#include "../../../common/_common.h"     // variableT & more.

static th_variableT* th_op__assignment__internal(
  th_variableT* const v0, th_variableT* const v1,
  const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(v1->state & TH_VARSTATE__RVALUE){
    th_error_report(TH_ERROR__ASSIGNMENT_RVALUE, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    return NULL;
  }
  if(v1->state & TH_VARSTATE__IMMEDIATE){
    th_error_report(TH_ERROR__ASSIGNMENT_IMMEDIATE, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    return NULL;
  }
  if(!th_typecheck_compatible((const th_variableT*[]){v0->type, v1->type}, 2, node->op, NULL, variables)){
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0->type, v1->type);
    return NULL;
  }
// v1 ~ assigned.
// v0 ~ assignee.
  const th_nameT conflicting = th_typecheck_top_lvl__many(
    v1->type,
    (th_nameT[]){ TH_QUALIFIER__CONST, TH_QUALIFIER__IMMUT, TH_QUALIFIER__CONSTEXPR }, 3,
    path, node->line, node->offset, err
  );
  if(conflicting){
    th_error_report__qualif(TH_ERROR__ASSIGNMENT_CONST, TH_ERROR__COMPILER, path, node->line, node->offset, err, conflicting);
    return NULL;
  }

  th_variable_clone__internal(v1, v0);

  return v1;
}

static th_variableT* th_op__assignment(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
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
  th_variableT* const result = th_op__assignment__internal(v0, v1, node, variables, path, err);
  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  return result;
}

#endif
