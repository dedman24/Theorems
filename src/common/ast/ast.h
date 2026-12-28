#ifndef TH_INTERPRETER_AST_H_INCLUDED
#define TH_INTERPRETER_AST_H_INCLUDED

#include "ctx.h"                                      // ast type.
#include "../tok.h"
#include "../fposT.h"
#include "../linking/vfastarr.h"
#include "../../tokeniser/tokeniser/scope/scope.h"

// stdlib includes.
#include "stdlib.h"                   // malloc, free.
#include "stdbool.h"                  // boolean types.

static th_astT* th_ast_acquire(th_astT* const restrict node){
  if(node) node->rc++;
  return node;
}

static inline bool th_ast_deacquire(th_astT* const restrict node){
  return --node->rc <= 0;
}

// initialises abstract syntax tree normally.
// does not touch internals.
// NEVER USE!
static th_astT* th_ast_init__weak(const th_tokT op, const th_fposT line, const th_fposT offset, const th_ast_typeT type, const th_ast_idT id){
  th_astT* const restrict node = calloc(1, sizeof(*node));

  node->id = id;
  node->op = op;
  node->line = line;
  node->offset = offset;
  node->type = type;

  return node;
}

static th_astT* th_ast_init_id(const th_nameT id, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
  const uint32_t key_ast[4] = { th_name_extract_id(id), 0, 0, TH_TOK__NAME };
  if(scope){
    th_astT* const restrict cse = th_tokeniser_scope_ast_search(scope, key_ast);
    if(cse) return cse;
  }

  th_astT* const restrict node = th_ast_init__weak(TH_TOK__NAME, line, offset, TH_AST__ID, scope->curr_id++);
  node->data.id = id;

  node->lvl_scope = th_name_extract_scope(id);
  if(th_tokeniser_scope_state_test(scope, TH_TOKENISER__CSE))
    th_tokeniser_scope_ast_put(scope, node->lvl_scope, key_ast, node);
  return node;
}

static th_astT* th_ast_init_if(
  th_astT* const condition, th_astT* const success, th_astT* const failure,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
  const uint32_t key_ast[4] = {
    condition->id,
    success? success->id: 0,
    failure? failure->id: 0,
    TH_TOK__IF
  };
  if(scope){
    th_astT* const restrict cse = th_tokeniser_scope_ast_search(scope, key_ast);
    if(cse) return cse;
  }

  th_astT* const restrict node = th_ast_init__weak(TH_TOK__IF, line, offset, TH_AST__IF, scope->curr_id++);
  node->data._if.condition = th_ast_acquire(condition); 
  node->data._if.success   = th_ast_acquire(success);
  node->data._if.failure   = th_ast_acquire(failure);
// gets highest scope level.
  const size_t l0 = condition->lvl_scope;
  const size_t l1 = success? success->lvl_scope: 0;
  const size_t l2 = failure? failure->lvl_scope: 0;
  node->lvl_scope = 
    l0 > l1?
      l0 > l2? l0: l2:
      l1 > l2? l1: l2;
  if(th_tokeniser_scope_state_test(scope, TH_TOKENISER__CSE))
    th_tokeniser_scope_ast_put(scope, node->lvl_scope, key_ast, node);
  return node;
}

static th_astT* th_ast_init_for(
  th_astT* const init, th_astT* const condition, th_astT* const update, th_astT* const code,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__FOR, line, offset, TH_AST__FOR, scope->curr_id++);
  node->data._for.init = th_ast_acquire(init);
  node->data._for.condition = th_ast_acquire(condition);
  node->data._for.update = th_ast_acquire(update);
  node->data._for.code = th_ast_acquire(code);
  node->lvl_scope = th_tokeniser_scope_countof(scope);
  return node;
}

static th_astT* th_ast_init_unary(th_astT* const src, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
  const uint32_t key_ast[4] = { src->id, 0, 0, tok};
  if(scope){
    th_astT* const restrict cse = th_tokeniser_scope_ast_search(scope, key_ast);
    if(cse) return cse;
  }

  th_astT* const restrict node = th_ast_init__weak(tok, line, offset, TH_AST__UNARY, scope->curr_id++);
  node->data._unary.src = th_ast_acquire(src);

  node->lvl_scope = src->lvl_scope;
  if(th_tokeniser_scope_state_test(scope, TH_TOKENISER__CSE))
    th_tokeniser_scope_ast_put(scope, node->lvl_scope, key_ast, node);
  return node;
}

static th_astT* th_ast_init_binary(th_astT* const s0, th_astT* const s1, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
  const uint32_t key_ast[4] = { s0->id, s1->id, 0, tok};
  if(scope){
    th_astT* const restrict cse = th_tokeniser_scope_ast_search(scope, key_ast);
    if(cse) return cse;
  }

  th_astT* const restrict node = th_ast_init__weak(tok, line, offset, TH_AST__BINARY, scope->curr_id++);
  node->data._binary.s0 = th_ast_acquire(s0);
  node->data._binary.s1 = th_ast_acquire(s1);

  node->lvl_scope = s0->lvl_scope > s1->lvl_scope? s0->lvl_scope: s1->lvl_scope;
  if(th_tokeniser_scope_state_test(scope, TH_TOKENISER__CSE))
    th_tokeniser_scope_ast_put(scope, node->lvl_scope, key_ast, node);
  return node;
}

// only one that does not fully initialise node.
static th_astT* th_ast_init_program(const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__OPENED_CURLY_BRACKET, line, offset, TH_AST__PROGRAM, scope->curr_id++);
  node->data.program.program = vfastarr_init(sizeof *node->data.program.program);
  node->lvl_scope = th_tokeniser_scope_countof(scope);
  return node;
}

static th_astT* th_ast_init_declaration(
  th_astT* const type, th_astT* const expr, th_variableT* const restrict var, const th_tokT tok,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(tok, line, offset, TH_AST__DECLARATION, scope->curr_id++);
  node->data._declaration.type = th_ast_acquire(type);
  node->data._declaration.expr = th_ast_acquire(expr);
  node->data._declaration.var  = var;
  node->lvl_scope = th_tokeniser_scope_countof(scope);
  return node;
}

// id id & 1, makes id ast node out of it.
// otherwise returns id casted to astT.
static th_astT* th_ast_make_id(const th_nameT id, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
  if(!(id & 1)) return (th_astT*)id;
  return th_ast_init_id(id, line, offset, scope);
}

// destroys th_astT* array initialised with vfastarr.
// may be passed NULL, still handles it.
static void th_ast_destroy__array(th_astT** const restrict arr){
  if(!arr) return;

  const size_t count = vfastarr_elcnt(arr, sizeof(*arr));
  for(size_t i = 0; i < count; i++){
    if(arr[i])
      th_ast_destroy(arr[i]);
  }

  vfastarr_destroy(arr);
}

static void th_ast_destroy(th_astT* const restrict node){
  if(!th_ast_deacquire(node)) return;
  if(th_normalise_r_populated(node->cached_norm))
    th_normalise_r_destroy(node->cached_norm);
  if(node->cached_type)
    th_ast_destroy(node->cached_type);

  switch(node->type){
    case TH_AST__ID: break;
    case TH_AST__IF:
      th_ast_destroy(node->data._if.condition);
      th_ast_destroy(node->data._if.success);
      th_ast_destroy(node->data._if.failure);
      break;
    case TH_AST__FOR:
      th_ast_destroy(node->data._for.init);
      th_ast_destroy(node->data._for.condition);
      th_ast_destroy(node->data._for.update);
      th_ast_destroy(node->data._for.code);
      break;
    case TH_AST__UNARY:
      th_ast_destroy(node->data._unary.src);
      break;
    case TH_AST__BINARY:
      th_ast_destroy(node->data._binary.s0);
      th_ast_destroy(node->data._binary.s1);
      break;
    case TH_AST__PROGRAM:
      th_ast_destroy__array(node->data.program.program);
      break;
    case TH_AST__DECLARATION:
      if(node->data._declaration.type) th_ast_destroy(node->data._declaration.type);
      if(node->data._declaration.expr) th_ast_destroy(node->data._declaration.expr);
      break;
  }
  free(node);
}

static void th_ast_clear_cache__array(th_astT** const restrict arr, const size_t lvl_curr){
  if(!arr) return;

  const size_t count = vfastarr_elcnt(arr, sizeof(*arr));
  for(size_t i = 0; i < count; i++){
    if(arr[i])
      th_ast_clear_cache(arr[i], lvl_curr);
  }
}

static void th_ast_clear_cache(th_astT* const restrict node, const size_t lvl_curr){
  if(!th_normalise_r_populated(node->cached_norm) || node->lvl_scope < lvl_curr) return;
  th_normalise_r_destroy(node->cached_norm);
  th_ast_destroy(node->cached_type);
  switch(node->type){
    case TH_AST__ID: break;
    case TH_AST__IF:
      th_ast_clear_cache(node->data._if.condition, lvl_curr);
      th_ast_clear_cache(node->data._if.success, lvl_curr);
      th_ast_clear_cache(node->data._if.failure, lvl_curr);
      break;
    case TH_AST__FOR:
      th_ast_clear_cache(node->data._for.init, lvl_curr);
      th_ast_clear_cache(node->data._for.condition, lvl_curr);
      th_ast_clear_cache(node->data._for.update, lvl_curr);
      th_ast_clear_cache(node->data._for.code, lvl_curr);
      break;
    case TH_AST__UNARY:
      th_ast_clear_cache(node->data._unary.src, lvl_curr);
      break;
    case TH_AST__BINARY:
      th_ast_clear_cache(node->data._binary.s0, lvl_curr);
      th_ast_clear_cache(node->data._binary.s1, lvl_curr);
      break;
    case TH_AST__PROGRAM:
      th_ast_clear_cache__array(node->data.program.program, lvl_curr);
      break;
    case TH_AST__DECLARATION:
      if(node->data._declaration.type) th_ast_clear_cache(node->data._declaration.type, lvl_curr);
      if(node->data._declaration.expr) th_ast_clear_cache(node->data._declaration.expr, lvl_curr);
      break;
  }
}

// clones src to dst, specific to function calls.
static void th_ast_clone__funcall(th_astT* const dst, th_astT* const src, th_variable_ctxT* const restrict variables){
  switch(dst->type){
    case TH_AST__ID:
      th_variableT* const v_src = th_variable_search(variables, src->data.id);
      th_variableT* const v_dst = th_variable_search(variables, dst->data.id);
      th_variable_internal_destroy(v_dst->internal);
      v_dst->internal = th_variable_internal_acquire(v_src->internal);
      v_dst->replacement = src->data.id;          // so that when processing `src->data.id` replaces `dst->data.id` in normalised AST.
      break;
    case TH_AST__IF:
      th_ast_clone__funcall(dst->data._if.condition, src->data._if.condition, variables);
      th_ast_clone__funcall(dst->data._if.success, src->data._if.success, variables);
      th_ast_clone__funcall(dst->data._if.failure, src->data._if.failure, variables);
      break;
    case TH_AST__FOR:
      th_ast_clone__funcall(dst->data._for.init, src->data._for.init, variables);
      th_ast_clone__funcall(dst->data._for.condition, src->data._for.condition, variables);
      th_ast_clone__funcall(dst->data._for.update, src->data._for.update, variables);
      th_ast_clone__funcall(dst->data._for.code, src->data._for.code, variables);
      break;
    case TH_AST__UNARY:
      th_ast_clone__funcall(dst->data._unary.src, src->data._unary.src, variables);
      break;
    case TH_AST__BINARY:
      th_ast_clone__funcall(dst->data._binary.s0, src->data._binary.s0, variables);
      th_ast_clone__funcall(dst->data._binary.s1, src->data._binary.s1, variables);
      break;
    case TH_AST__PROGRAM:
      const size_t c_program = vfastarr_elcnt(dst->data.program.program, sizeof *dst->data.program.program);
      for(size_t i = 0; i < c_program; i++)
        th_ast_clone__funcall(dst->data.program.program[i], src->data.program.program[i], variables);
      break;
    case TH_AST__DECLARATION:
      dst->data._declaration.var = src->data._declaration.var;
      th_ast_clone__funcall(dst->data._declaration.type, src->data._declaration.type, variables);
      th_ast_clone__funcall(dst->data._declaration.expr, src->data._declaration.expr, variables);
      break;
  }
}

#endif
