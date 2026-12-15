#ifndef TH_TYPECHECK_OPS_ARITY_H_INCLUDED
#define TH_TYPECHECK_OPS_ARITY_H_INCLUDED

#include "_include.h"

// for n-arity ops, we need a table of types and their allowed operation.
// smth like:
// TH_TOK__PLUS
//    i8,  i8.
//    i16, i16.
//    i32, i32.
//    i64, i64.
// and so on.
// whenever we encounter a type mismatch, we also need to see if a subtype conversion function exists between the two.
// our subtype coercion algorithm is that:
//  in any binary op between A, B, whenever there is no operation between the two, we try to convert B to A's type and see if it typechecks.
//  we try to convert A to B's type otherwise.
//  if it fails in both cases, we report a type error.
// it is dead simple. anything else would be too complex and rather unintuitive tbh.
// since it's the simplest subtype coercion algorithm that I can think of, it also means that changes _shouldn't_ break any existing program.

static th_astT* th_typecheck_funcall(
  th_astT* const arg, th_astT* const fun, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(fun->op != TH_TOK__ARROW)
    return NULL;

  return th_typecheck_compatible__ast(fun->data._binary.s1, arg, tc)?
    fun->data._binary.s0: NULL;
}

// `:` is a compile-time judgement that enforces equality between operations.
// 
static th_astT* th_typecheck_colon(
  th_astT* const expected, th_astT* const actual, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){

}

// returns type of expression.
static th_astT* th_typecheck_binary(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* const s0 = th_typecheck__ast(node->data._binary.s0, tc, path, err);
  if(!s0){
    node->cached_type = th_typevar(TH_TYPE__VOID);
    return NULL;
  }
  th_astT* const s1 = th_typecheck__ast(node->data._binary.s1, tc, path, err);
  if(!s1){
    node->cached_type = th_typevar(TH_TYPE__VOID);
    return NULL;
  }
// function calls are a special case.
  if(node->op == TH_TOK__FUNCALL){
    th_astT* const rtype = th_typecheck_funcall(s0, s1, tc, path, err);
    if(!rtype) node->cached_type = th_typevar(TH_TYPE__VOID);
    return rtype;
  }
  else if(node->op == TH_TOK__COLON){
    th_astT* const rtype = th_typecheck_colon(s0, s1, tc, path, err);
    if(!rtype) node->cached_type = th_typevar(TH_TYPE__VOID);
    return rtype;
  }

  th_variableT* const result = th_ast_bbst_search_rtype(tc->b_ops[node->op], (const th_astT*[]){s0, s1});
  if(!result){
    th_error_report__str_type_2(TH_ERROR__TYPE_BINARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], s0, s1);
    node->cached_type = th_typevar(TH_TYPE__VOID);
    return NULL;
  }
  node->cached_type = result;
  return result->internal.type->tree;
}

// returns type of expression.
static th_astT* th_typecheck_unary(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* const restrict src = th_typecheck__ast(node->data._unary.src, tc, path, err);
  if(!src){
    node->cached_type = th_typevar(TH_TYPE__VOID);
    return NULL;
  }

  th_variableT* const result = th_ast_ubst_search_rtype(tc->u_ops[node->op], src);
  if(!result){
    th_error_report__str_type(TH_ERROR__TYPE_UNARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], src);
    node->cached_type = th_typevar(TH_TYPE__VOID);
    return NULL;
  }
  node->cached_type = result;
  return result->internal.type->tree;
}

#endif
