#ifndef TH_INTERPRETER_OPS_BINARY_H_INCLUDED
#define TH_INTERPRETER_OPS_BINARY_H_INCLUDED

// arithmetic th ops.

#include "_include.h"                       // ast, ctx stuff.
#include "../../common/_common.h"         // variableT & more.
#include "../../typecheck/dispatch.h"     // obtaining 'dispatch' type.

// for operators, various overloads exist.



static void th_op__add_ptr(const th_variableT* const ptr, const th_variableT* const value, th_variableT* const restrict result){
  const th_typecheck_dispatchE dispatch = th_typecheck_dispatch_get(value->internal.type->tree); 

  switch(dispatch){
    case TH_DISPATCH__I: result->internal.p = ptr->internal.p + value->internal.i; break;
    case TH_DISPATCH__U: result->internal.p = ptr->internal.p + value->internal.u; break;
  }
}

static th_variableT* th_op__add__internal(
  const th_variableT* const v0, const th_variableT* const v1,
  const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_typecheck_dispatchE dispatch = th_typecheck_dispatch_get(v1->type->internal.type->tree); 
// MUST be v1->type in the case v1 is of type ptr.
  th_variableT* const restrict result = th_variable_init(NULL, 0, v1->type, th_varstate_op2(v0->state, v1->state) | TH_VARSTATE__RVALUE | TH_VARSTATE__FREEALL);  
  switch(dispatch){
    case TH_DISPATCH__I: result->internal.i = v0->internal.i + v1->internal.i; break;
    case TH_DISPATCH__U: result->internal.u = v0->internal.u + v1->internal.u; break;
    case TH_DISPATCH__F: result->internal.f = v0->internal.f + v1->internal.f; break;
  }

  return result;
}

static th_variableT* th_op__add(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  th_variableT *const v0 = th_normalise(node->data._binary.s0, variables, path, err),
               *const v1 = th_normalise(node->data._binary.s1, variables, path, err);
  if(!v0 || !v1){
    if(v0 && v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1 && v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }

  th_variableT* const restrict dst = th_op__add__internal(v0, v1, node, variables, path, err);

  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return dst;
}


static th_variableT* th_op__sub__internal(
  const th_variableT* const v0, const th_variableT* const v1,
  const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_typecheck_dispatchE dispatch = th_typecheck_dispatch_get(v1->type->internal.type->tree); 
// MUST be v1->type in the case v1 is of type ptr.
  th_variableT* const restrict result = th_variable_init(NULL, 0, v1->type, th_varstate_op2(v0->state, v1->state) | TH_VARSTATE__RVALUE | TH_VARSTATE__FREEALL);  
  switch(dispatch){
    case TH_DISPATCH__I8:  
    case TH_DISPATCH__I16:
    case TH_DISPATCH__I32: result->internal.i32 = v1->internal.i32 - v0->internal.i32; break;
    case TH_DISPATCH__I64: result->internal.i64 = v1->internal.i64 - v0->internal.i64; break;

    case TH_DISPATCH__U8:
    case TH_DISPATCH__U16:
    case TH_DISPATCH__U32:
    case TH_DISPATCH__U64:
  }

  return result;
}

static th_variableT* th_op__sub(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  th_variableT *const v0 = th_normalise(node->data._binary.s0, variables, path, err),
               *const v1 = th_normalise(node->data._binary.s1, variables, path, err);
  if(!v0 || !v1){
    if(v0 && v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1 && v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }

  th_variableT* const restrict dst = th_op__sub__internal(v0, v1, node, variables, path, err);

  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return dst;
}

#endif
