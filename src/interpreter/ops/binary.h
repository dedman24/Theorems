#ifndef TH_INTERPRETER_OPS_BINARY_H_INCLUDED
#define TH_INTERPRETER_OPS_BINARY_H_INCLUDED

// arithmetic th ops.

#include "../ctx.h"                     // ast, ctx stuff.
#include "typecheck.h"                  // typechecking ops.
#include "../../common/_common.h"       // variableT & more.

static void th_op__add_ptr(const th_variableT* const ptr, const th_variableT* const value, th_variableT* const restrict result){
  const struct th_typecheck_top_lvl_getS top = th_typecheck_top_lvl_get(value->internal.type->tree); 

  switch(top.dispatch){
    case TH_TYPE__I8:  result->internal.ptr = ptr->internal.ptr + value->internal.i8;  break;
    case TH_TYPE__I16: result->internal.ptr = ptr->internal.ptr + value->internal.i16; break;
    case TH_TYPE__I32: result->internal.ptr = ptr->internal.ptr + value->internal.i32; break;
    case TH_TYPE__I64: result->internal.ptr = ptr->internal.ptr + value->internal.i64; break;

    case TH_TYPE__U8:  result->internal.ptr = ptr->internal.ptr + value->internal.u8;  break;
    case TH_TYPE__U16: result->internal.ptr = ptr->internal.ptr + value->internal.u16; break;
    case TH_TYPE__U32: result->internal.ptr = ptr->internal.ptr + value->internal.u32; break;
    case TH_TYPE__U64: result->internal.ptr = ptr->internal.ptr + value->internal.u64; break;
  }
}

static th_variableT* th_op__add__internal(
  const th_variableT* const v0, const th_variableT* const v1,
  const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_nameT dispatch;
  if(!th_typecheck_compatible((const th_variableT*[]){v0->type, v1->type}, 2, node->op, &dispatch, variables)){
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0->type, v1->type);
    return NULL;
  }
// MUST be v1->type in the case v1 is of type ptr.
  th_variableT* const restrict result = th_variable_init(NULL, 0, v1->type, th_varstate_op2(v0->state, v1->state) | TH_VARSTATE__RVALUE | TH_VARSTATE__FREEALL);  
  switch(dispatch){
    case TH_TYPE__I8:  
    case TH_TYPE__I16:
    case TH_TYPE__I32: result->internal.i32 = v0->internal.i32 + v1->internal.i32; break;
    case TH_TYPE__I64: result->internal.i64 = v0->internal.i64 + v1->internal.i64; break;

    case TH_TYPE__U8:
    case TH_TYPE__U16:
    case TH_TYPE__U32:
    case TH_TYPE__U64:

    case TH_TYPE__F8:
    case TH_TYPE__F16:
    case TH_TYPE__F32:
    case TH_TYPE__F64:

    case TH_TYPE__CHAR8:
    case TH_TYPE__BOOLEAN:

    case TH_QUALIFIER__PTR:
    case TH_QUALIFIER__REF:
      th_op__add_ptr(v1, v0, result);
  }

  return result;
}

static th_variableT* th_op__add(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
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

  th_variableT* const restrict dst = th_op__add__internal(v0, v1, node, variables, path, err);

  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return dst;
}

#endif
