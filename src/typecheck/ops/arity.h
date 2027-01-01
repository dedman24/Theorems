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
  th_astT* const fun, th_astT* const arg, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// TODO: handle edge case.
  if(fun->op != TH_TOK__ARROW){
    th_error_report(TH_ERROR__TYPE_FUNCALL, TH_ERROR__COMPILER, path, fun->line, fun->offset, err);
    return NULL;
  }
  th_ast_clear_cache(fun, fun->lvl_scope);
  th_ast_clone__funcall(fun, arg, tc->variables);
  th_astT* const expected = th_typecheck__ast(fun, tc, path, err);

  if(!th_typecheck_compatible__ast(expected, fun->data._binary.s1, tc->variables))
    th_error_report__str_type_2(TH_ERROR__TYPE_BINARY_EXPECTED, TH_ERROR__COMPILER, path, fun->line, fun->offset, err, tc->variables, "funcall", arg, expected->data._binary.s1);

  th_astT* const t_return = th_ast_acquire(expected->data._binary.s0);
  th_ast_destroy(expected);

  th_astT* const t_return_normalised = th_normalise(t_return, tc->variables, path, err);
  th_ast_destroy(t_return);

  return t_return_normalised;
}

// optimised version for specifically 2 args
static th_astT* th_typecheck_funcall__2(
  th_astT* const fun, th_astT* const arg0, th_astT* const arg1, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// TODO: handle edge case.
  if(fun->op != TH_TOK__ARROW){
    th_error_report(TH_ERROR__TYPE_FUNCALL, TH_ERROR__COMPILER, path, fun->line, fun->offset, err);
    return NULL;
  }
  th_ast_clear_cache(fun, fun->lvl_scope);
  th_ast_clone__funcall(fun->data._binary.s0, arg0, tc->variables);
  th_ast_clone__funcall(fun->data._binary.s1, arg1, tc->variables);
  th_astT* const expected = th_typecheck__ast(fun, tc, path, err);

  if(!th_typecheck_compatible__ast(expected, fun->data._binary.s1, tc->variables))
    th_error_report__str_type_3(TH_ERROR__TYPE_FUNCALL_EXPECTED, TH_ERROR__COMPILER, path, fun->line, fun->offset, err, tc->variables, "funcall", arg0, arg1, expected->data._binary.s1);

  th_astT* const t_return = th_ast_acquire(expected->data._binary.s0);
  th_ast_destroy(expected);

  th_astT* const t_return_normalised = th_normalise(t_return, tc->variables, path, err);
  th_ast_destroy(t_return);

  return t_return_normalised;
}

static th_astT* th_typecheck_special(
  const th_tokT tok, th_astT* const s0, th_astT* const s1, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// guaranteed to not delete null because of above
  th_ast_deacquire(s0);
  th_ast_deacquire(s1);
  return th_ast_init_binary(s0, s1, tok, 0, 0, NULL);
}

// `:` is a compile-time judgement that enforces equality between operations.
static th_astT* th_typecheck_colon(
  th_astT* const restrict node, th_astT* const actual, th_astT* const t_expected, 
  th_typecheckerT* const restrict tc, rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_ast_destroy(t_expected);
  th_astT* const expected = th_normalise(node->data._binary.s0, tc->variables, path, err);

  if(!th_typecheck_compatible__ast(actual, expected, tc->variables))
    th_error_report__str_type_2(TH_ERROR__TYPE_BINARY_EXPECTED, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], actual, expected);
  
  th_ast_destroy(actual);
  return expected;
}

// returns type of expression.
static th_astT* th_typecheck_binary(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* const s0 = th_typecheck__ast(node->data._binary.s0, tc, path, err);
  th_astT* const s1 = th_typecheck__ast(node->data._binary.s1, tc, path, err);

// function calls are a special case.
  if(node->op == TH_TOK__COLON) return th_typecheck_colon(node, s0, s1, tc, path, err);
  else if(node->op == TH_TOK__FUNCALL) return th_typecheck_funcall(s1, s0, tc, path, err);
  else if(
    node->op == TH_TOK__COMMA ||
    node->op == TH_TOK__ARROW
  )
    return th_typecheck_special(node->op, s0, s1, tc, path, err);
  else if(node->op == TH_TOK__TO)
    return th_typecheck_special(TH_TOK__ARROW, s0, s1, tc, path, err);

  th_variableT* const result = th_ast_bbst_search(tc->variables->b_ops[th_variable_ctx_b_ops_idx(node->op)], (const th_astT*[]){s0, s1});
  if(!result)       // TODO: fix this edge case.
    th_error_report__str_type_2(TH_ERROR__TYPE_BINARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], s0, s1);
  return th_typecheck_funcall__2(result->type, s0, s1, tc, path, err);
}

// `enum` always returns `type` as its type.
static th_astT* th_typecheck_enum(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  return th_ast_acquire(th_type__var->internal.canonical);
}

// returns type of expression.
static th_astT* th_typecheck_unary(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(node->op == TH_TOK__ENUM)
    return th_typecheck_enum(node, tc, path, err);
  th_astT* const restrict src = th_typecheck__ast(node->data._unary.src, tc, path, err);
  th_variableT* const result = th_ast_ubst_search(tc->variables->u_ops[th_variable_ctx_u_ops_idx(node->op)], src);
  if(!result)       // TODO: fix this edge case.
    th_error_report__str_type(TH_ERROR__TYPE_UNARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], src);
  return th_typecheck_funcall(result->type, src, tc, path, err);
}

#endif
