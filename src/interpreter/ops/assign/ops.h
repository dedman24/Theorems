#ifndef TH_INTERPRETER_OPS_ASSIGN_OP_H_INCLUDED
#define TH_INTERPRETER_OPS_ASSIGN_OP_H_INCLUDED

#include "../../ctx.h"          // basic ctx handling stuff.
#include "../binary.h"          // th_op__add.
#include "assignment.h"         // assignment.

static th_variableT* th_op__assign_mul(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_div(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_mod(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_add(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }
  if(node->data._binary.s1->type != TH_AST__ID){
    th_error_report(TH_ERROR__ASSIGNMENT_RVALUE, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    return NULL;
  }

  th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err),
               *const v1 = th_interpret(node->data._binary.s1, variables, path, err);

  th_variableT* const result = th_op__add__internal(v0, v1, node, variables, path, err);
  if(!result){
    if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }
  th_variableT* const assignment = th_op__assignment__internal(result, v1, node, variables, path, err);
  if(!assignment){
    if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    if(result->state & TH_VARSTATE__FREEALL) th_variable_destroy(result);
    return NULL;
  }
  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(result->state & TH_VARSTATE__FREEALL) th_variable_destroy(result);
  if(assignment->state & TH_VARSTATE__FREEALL) th_variable_destroy(assignment);
  return v1;
}

static th_variableT* th_op__assign_sub(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_and(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_or (const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_xor(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_shl(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_shr(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_rol(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}

static th_variableT* th_op__assign_ror(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  return NULL;
}


#endif
