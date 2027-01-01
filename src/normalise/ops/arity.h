#ifndef TH_NORMALISE_OPS_ARITY_H_INCLUDED
#define TH_NORMALISE_OPS_ARITY_H_INCLUDED

#include "_includes.h"
#include "_rtype.h"

// performs normalisation on function calls.
static th_normalise_rT th_normalise_funcall(
  th_astT* const fun, th_astT* const funtype, const th_normalise_rT arg, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// function type guaranteed to store scope lvl function is in since function MUST have some args and those args MUST be named.
  th_ast_clear_cache(fun, fun->cached_type->lvl_scope);
  th_ast_clone__funcall(funtype, arg.ast, variables);
  return th_normalise__backend(fun, variables, path, err);      // already replaces names by itself.
}

// special function call normalisation used with binary ops, faster than normal case, expects two args.
static th_normalise_rT th_normalise_funcall__2(
  th_astT* const fun, th_astT* const funtype, const th_normalise_rT arg0, const th_normalise_rT arg1, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_ast_clear_cache(fun, fun->cached_type->lvl_scope);
  th_ast_clone__funcall(funtype->data._binary.s0, arg0.ast, variables);
  th_ast_clone__funcall(funtype->data._binary.s1, arg1.ast, variables);
  return th_normalise__backend(fun, variables, path, err);
}

static th_normalise_rT th_normalise_comma(
// make s0, s1 ptrs so that they're passed in registers? -> this function's inlined anyways, doesn't matter.
  const th_normalise_rT s0, const th_normalise_rT s1, th_astT* const restrict self,
  th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
){
// (s0 normalised, s1 normalised) -> (s0, s1) normalised.
// PROOF:
// `,` itself as an operator cannot be normalised further than itself; `s0, s1` evaluates to `s0, s1` itself.
// not really the most optimised code. oh well.
  const int p_flags = s0.flags & s1.flags;
  if(p_flags & TH_NORM__SELF){
    th_normalise_r_destroy(s0);
    th_normalise_r_destroy(s1);
    return th_normalise_r_make(self, p_flags);
  }
  th_astT* const restrict r_node = th_ast_init_binary(s0.ast, s1.ast, TH_TOK__COMMA, 0, 0, NULL);
  th_ast_deacquire(s0.ast);
  th_ast_deacquire(s1.ast);
  return th_normalise_r_make(r_node, p_flags);
}

static th_normalise_rT th_normalise_colon(
// make s0, s1 ptrs so that they're passed in registers? -> this function's inlined anyways, doesn't matter.
  const th_normalise_rT effective, const th_normalise_rT expected, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_normalise_r_destroy(effective);
  return th_normalise_r_make__noacq(expected.ast, effective.flags & expected.flags & ~TH_NORM__SELF);
}

static th_normalise_rT th_normalise_binary(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_normalise_rT s0 = th_normalise__backend(node->data._binary.s0, variables, path, err);
  const th_normalise_rT s1 = th_normalise__backend(node->data._binary.s1, variables, path, err);

  if(node->op == TH_TOK__FUNCALL)
    return th_normalise_funcall(s1.ast, node->data._binary.s1->cached_type, s0, variables, path, err);
  if(node->op == TH_TOK__COMMA)
    return th_normalise_comma(s1, s0, node, variables, path, err);
  else if(node->op == TH_TOK__COLON)
    return th_normalise_colon(s1, s0, variables, path, err);

  th_variableT* const restrict fun = th_ast_bbst_search(
    variables->b_ops[th_variable_ctx_u_ops_idx(node->op)],
    (const th_astT*[]){
      node->data._binary.s0->cached_type,
      node->data._binary.s1->cached_type
    }
  );
  return th_normalise_funcall__2(fun->internal.canonical, fun->type, s0, s1, variables, path, err);
}

// `src.ast`, what the enum evaluates to, is just a list of the inhabitants.
static th_normalise_rT th_normalise_enum(
  th_normalise_rT src, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  return th_normalise_r_make__noacq(src.ast, src.flags & ~TH_NORM__SELF);
}

static th_normalise_rT th_normalise_unary(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_normalise_rT src = th_normalise__backend(node->data._unary.src, variables, path, err);
  if(node->op == TH_TOK__ENUM)
    th_normalise_enum(src, variables, path, err);

  th_variableT* const restrict fun = th_ast_ubst_search(
    variables->u_ops[th_variable_ctx_u_ops_idx(node->op)],
    node->data._unary.src->cached_type
  );
  return th_normalise_funcall(fun->internal.canonical, fun->type, src, variables, path, err);
}

#endif
