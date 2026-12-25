#ifndef TH_NORMALISE_OPS_ARITY_H_INCLUDED
#define TH_NORMALISE_OPS_ARITY_H_INCLUDED

#include "_includes.h"
#include "_rtype.h"

// 25/12/2026 ~ old version of 'normalise/ops/arity.h' I keep around in case I ever need it.

// how should normalisation of functions work?
// we assume typechecking has already been performed and that code typechecks.
// - clone variables into function args.
// - normalise function.
// ISSUE: old normalisation cache impedes us from doing this.
// we have to clear old normalisations.

static void th_normalise_funcall__clone(th_astT* const dst, th_astT* const src, th_variable_ctxT* const restrict variables){
  switch(dst->type){
    case TH_AST__ID:
      th_variableT* const v_src = th_variable_search(variables, src->data.id);
      th_variableT* const v_dst = th_variable_search(variables, dst->data.id);
// alright to do this without acquire or anything because function parameters by themselves can _never_ be populated.
      v_dst->internal = v_src->internal;
      break;
    case TH_AST__BINARY:
      th_normalise_funcall__clone(dst->data._binary.s0, src->data._binary.s0, variables);
      th_normalise_funcall__clone(dst->data._binary.s1, src->data._binary.s1, variables);
      break;
// IF, FOR, UNARY, DECLARATION are impossible to encounter as variable contents because they are always normalisable.
  }
}

// performs normalisation on function calls.
static th_variableT* th_normalise_funcall(
  th_variableT* const fun, th_variableT* const arg, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// function type guaranteed to store scope lvl function is in since function MUST have some args and those args MUST be named.
  th_ast_clear_cached_norm(fun->internal, fun->type->internal->lvl_scope);
  th_normalise_funcall__clone(fun->type->internal, arg->internal, variables);
  th_variableT* const normalised = th_normalise(fun->internal, variables, path, err);
// ugly gamble, might not work; requires testing.
// idea: normalise__backend returns variableT.
// ideally we'd return this variableT directly, but its type might not be normalised using the variables we just cloned.
// we therefore normalise the type, we then basically clone `normalised` and return this new normalised variable.
// ISSUES:
// - we don't know for how long `normalised->internal` is valid, without changing, until the full tc is finished.
// - this might be very inefficient.
// who dares, wins.
  th_variableT* const t_result = th_normalise(normalised->type->internal, variables, path, err);
  th_variableT* const restrict result = th_variable_add(variables, th_variable_name(variables, NULL), NULL, 0, t_result, TH_VARSTATE__NONE);
  result->internal = th_ast_acquire(normalised->internal);
  return result;
}

// special function call normalisation used with binary ops, faster than normal case, expects two args.
static th_variableT* th_normalise_funcall__2(
  th_variableT* const fun, th_variableT* const arg0, th_variableT* const arg1, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_ast_clear_cached_norm(fun->internal, fun->type->internal->lvl_scope);
  th_normalise_funcall__clone(fun->type->internal->data._binary.s0, arg0->internal, variables);
  th_normalise_funcall__clone(fun->type->internal->data._binary.s1, arg1->internal, variables);
  th_variableT* const normalised = th_normalise(fun->internal, variables, path, err);
// read th_normalise_funcall.
  th_variableT* const t_result = th_normalise(normalised->type->internal, variables, path, err);
  th_variableT* const restrict result = th_variable_add(variables, th_variable_name(variables, NULL), NULL, 0, t_result, TH_VARSTATE__NONE);
  result->internal = th_ast_acquire(normalised->internal);
  return result;
  return NULL;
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

  th_astT* const restrict t_ast = th_ast_init_binary(s0->type->internal, s1->type->internal, TH_TOK__COMMA, 0, 0, NULL);
  th_variableT* const restrict t_pair = th_variable_add(variables, th_variable_name(variables, NULL), NULL, 0, th_type__var, TH_VARSTATE__NONE);
  t_pair->internal = th_ast_acquire(t_ast);

  th_astT* const restrict v_ast = th_ast_init_binary(s0->internal, s1->internal, TH_TOK__COMMA, 0, 0, NULL);
  th_variableT* const restrict v_pair = th_variable_add(variables, th_variable_name(variables, NULL), NULL, 0, t_pair, TH_VARSTATE__NONE);
  v_pair->internal = th_ast_acquire(v_ast);

  return v_pair;
}

static th_normalise_rT th_normalise_comma(
// make s0, s1 ptrs so that they're passed in registers? -> this function's inlined anyways, doesn't matter.
  const th_normalise_rT s0, const th_normalise_rT s1, th_astT* const restrict self,
  th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err
);

static th_normalise_rT th_normalise_binary(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const s0 = th_normalise(node->data._binary.s0, variables, path, err);
  if(!s0) return NULL;
  th_variableT* const s1 = th_normalise(node->data._binary.s0, variables, path, err);
  if(!s1) return NULL;

  th_normalise_rT result;
  if(node->op == TH_TOK__FUNCALL)
    result = th_normalise_funcall(s1, s0, variables, path, err);
  if(node->op == TH_TOK__COMMA)
    return th_normalise_comma(s1, s0, variables, node, path, err);
  else if(node->op == TH_TOK__COLON)
    return th_normalise_colon(s1, s0, variables, path, err);
  else{
    th_variableT* const restrict fun = th_ast_bbst_search(
      variables->b_ops[th_variable_ctx_u_ops_idx(node->op)],
      (const th_astT*[]){s0->type->internal, s1->type->internal}
    );
    result = th_normalise_funcall__2(fun, s0, s1, variables, path, err);
  }

  return result;
}

static th_normalise_rT th_normalise_unary(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const src = th_normalise(node->data._unary.src, variables, path, err);
  if(!src) return NULL;
  th_variableT* const restrict fun = th_ast_ubst_search(variables->u_ops[th_variable_ctx_u_ops_idx(node->op)], src->type->internal);
  th_variableT* const result = th_normalise_funcall(fun, src, variables, path, err);

  return result;
}

#endif
