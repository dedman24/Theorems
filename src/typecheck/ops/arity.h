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

// returns type of expression.
static th_variableT* th_typecheck_binary(
  const th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const restrict s0 = th_typecheck__ast(node->data._binary.s0, tc, path, err);
  if(!s0) return NULL;
  th_variableT* const restrict s1 = th_typecheck__ast(node->data._binary.s1, tc, path, err);
  if(!s1) return NULL;

  th_variableT* const result = th_ast_bbst_search_rtype(tc->b_ops[node->op], (const th_astT*[]){s0->internal.type->tree, s1->internal.type->tree});
  if(!result){
    th_error_report__str_type_2(TH_ERROR__TYPE_BINARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], s0->internal.type->tree, s1->internal.type->tree);
    return NULL;
  }
  return result;
}

// returns type of expression.
static th_variableT* th_typecheck_unary(
  const th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const restrict src = th_typecheck__ast(node->data._unary.src, tc, path, err);
  if(!src) return NULL;

  th_variableT* const result = th_ast_ubst_search_rtype(tc->u_ops[node->op], src->internal.type->tree);
  if(!result){
    th_error_report__str_type(TH_ERROR__TYPE_UNARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], src->internal.type->tree);
    return NULL;
  }
  return result;
}

#endif
