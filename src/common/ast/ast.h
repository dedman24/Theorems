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
  th_astT* const restrict cse = th_tokeniser_scope_ast_search(
    scope,
    (const uint32_t[]){id, id >> 32, 0, TH_TOK__NAME}
  );
  if(cse) return cse;

  th_astT* const restrict node = th_ast_init__weak(TH_TOK__NAME, line, offset, TH_AST__ID, scope->curr_id++);
  node->data.id = id;
  return node;
}

static th_astT* th_ast_init_if(
  th_astT* const condition, th_astT* const success, th_astT* const failure,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
// no CSE because is pointless, or so seems to me.
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__IF, line, offset, TH_AST__IF, scope->curr_id++);
  node->data._if.condition = th_ast_acquire(condition); 
  node->data._if.success   = th_ast_acquire(success);
  node->data._if.failure   = th_ast_acquire(failure);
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
  return node;
}

static th_astT* th_ast_init_defer(th_astT* const code, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__DEFER, line, offset, TH_AST__DEFER, scope->curr_id++);
  node->data._defer.code = th_ast_acquire(code);
  return node;
}

static th_astT* th_ast_init_while(
  th_astT* const condition, th_astT* const code, const bool dowhile,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(dowhile? TH_TOK__DO: TH_TOK__WHILE, line, offset, TH_AST__WHILE, scope->curr_id++);
  node->data._while.condition = th_ast_acquire(condition);
  node->data._while.code = th_ast_acquire(code);
  node->data._while.dowhile = dowhile;
  return node;
}

static th_astT* th_ast_init_match(
  th_astT* const expr, th_astT* const cases,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__MATCH, line, offset, TH_AST__MATCH, scope->curr_id++);
  node->data._match.expr = th_ast_acquire(expr);
  node->data._match.cases = th_ast_acquire(cases);
  return node;
}

static th_astT* th_ast_init_unary(th_astT* const src, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
  th_astT* const restrict cse = th_tokeniser_scope_ast_search(scope, (const uint32_t[]){src->id, 0, 0, tok});
  if(cse) return cse;

  th_astT* const restrict node = th_ast_init__weak(tok, line, offset, TH_AST__UNARY, scope->curr_id++);
  node->data._unary.src = th_ast_acquire(src);
  return node;
}

static th_astT* th_ast_init_binary(th_astT* const s0, th_astT* const s1, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
  th_astT* const restrict cse = th_tokeniser_scope_ast_search(scope, (const uint32_t[]){s0->id, s1->id, 0, tok});
  if(cse) return cse;

  th_astT* const restrict node = th_ast_init__weak(tok, line, offset, TH_AST__BINARY, scope->curr_id++);
  node->data._binary.s0 = th_ast_acquire(s0);
  node->data._binary.s1 = th_ast_acquire(s1);
  return node;
}

// only one that does not fully initialise node.
static th_astT* th_ast_init_program(const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope){
// no CSE because is pointless.
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__OPENED_CURLY_BRACKET, line, offset, TH_AST__PROGRAM, scope->curr_id++);
  node->data.program.program = vfastarr_init(sizeof *node->data.program.program);
  return node;
}

static th_astT* th_ast_init_declaration(
  th_astT* const type, th_astT* const expr, th_astT* const var,
  const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope
){
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__LET, line, offset, TH_AST__DECLARATION, scope->curr_id++);
  node->data._declaration.type = th_ast_acquire(type);
  node->data._declaration.expr = th_ast_acquire(expr);
  node->data._declaration.var  = th_ast_acquire(var);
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
    case TH_AST__DEFER:
      th_ast_destroy(node->data._defer.code);
      break;
    case TH_AST__WHILE:
      th_ast_destroy(node->data._while.condition);
      th_ast_destroy(node->data._while.code);
      break;
    case TH_AST__MATCH:
      th_ast_destroy(node->data._match.expr);
      th_ast_destroy(node->data._match.cases);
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
      th_ast_destroy(node->data._declaration.type);
      th_ast_destroy(node->data._declaration.expr);
      break;
  }
  free(node);
}

static void th_ast_destroy_section(th_astT* const node, const th_astT* const target);

// destroys th_astT* array initialised with vfastarr.
// may be passed NULL, still handles it.
static void th_ast_destroy_section__array(th_astT** const restrict arr, const th_astT* const target){
  if(!arr) return;

  const size_t count = vfastarr_elcnt(arr, sizeof(*arr));
  for(size_t i = 0; i < count; i++)
    th_ast_destroy_section(arr[i], target);

  vfastarr_destroy(arr);
}

// destroys section of AST until target node.
static void th_ast_destroy_section(th_astT* const node, const th_astT* const target){
  if(node == target) return;
  switch(node->type){
    case TH_AST__ID: break;
    case TH_AST__IF:
      th_ast_destroy_section(node->data._if.condition, target);
      th_ast_destroy_section(node->data._if.success, target);
      th_ast_destroy_section(node->data._if.failure, target);
      break;
    case TH_AST__FOR:
      th_ast_destroy_section(node->data._for.init, target);
      th_ast_destroy_section(node->data._for.condition, target);
      th_ast_destroy_section(node->data._for.update, target);
      th_ast_destroy_section(node->data._for.code, target);
      break;
    case TH_AST__DEFER:
      th_ast_destroy_section(node->data._defer.code, target);
      break;
    case TH_AST__WHILE:
      th_ast_destroy_section(node->data._while.condition, target);
      th_ast_destroy_section(node->data._while.code, target);
      break;
    case TH_AST__MATCH:
      th_ast_destroy_section(node->data._match.expr, target);
      th_ast_destroy_section(node->data._match.cases, target);
      break;
    case TH_AST__UNARY:
      th_ast_destroy_section(node->data._unary.src, target);
      break;
    case TH_AST__BINARY:
      th_ast_destroy_section(node->data._binary.s0, target);
      th_ast_destroy_section(node->data._binary.s1, target);
      break;
    case TH_AST__PROGRAM:
      th_ast_destroy_section__array(node->data.program.program, target);
      break;
    case TH_AST__DECLARATION:
      th_ast_destroy_section(node->data._declaration.type, target);
      th_ast_destroy_section(node->data._declaration.expr, target);
      break;
  }
  free(node);
}

static bool th_ast_equal(const th_astT* ast0, const th_astT* ast1){
  return true;
}

#endif
