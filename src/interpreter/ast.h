#ifndef TH_INTERPRETER_AST_H_INCLUDED
#define TH_INTERPRETER_AST_H_INCLUDED

#include "../common/tok.h"
#include "../common/fposT.h"
#include "../common/linking/vfastarr.h"

// stdlib includes.
#include "stdlib.h"                   // malloc, free.
#include "stdbool.h"                  // boolean types.

typedef struct th_astS th_astT;

typedef struct{
  th_astT* condition;
  th_astT* success;
  th_astT* failure;
} th_ast__ifT;

typedef struct{
  th_astT* init;
  th_astT* condition;
  th_astT* update;
  th_astT* code;
} th_ast__forT;

typedef struct{
  th_astT** code;                    // vfastarr.
} th_ast__deferT;

typedef struct{
  th_astT* condition;
  th_astT** code;                    // vfastarr.
  bool dowhile;                       // if true, this is a do-while statement; else it's a while.
} th_ast__whileT;

typedef struct{
  th_nameT id;
  th_astT** cases;                   // vfastarr.
} th_ast__switchT;

typedef struct{
  th_astT* src;
} th_ast__unaryT;

typedef struct{
  th_astT* s0;                       // right argument.
  th_astT* s1;                       // left argument.
} th_ast__binaryT;

typedef struct{
  th_astT* fun;                      // function to call.
  th_astT** args;                    // vfastarr, arguments to function.
} th_ast__funcallT;

typedef struct{
  th_astT** program;                 // vfastarr.
} th_ast__programT;

typedef struct{
  th_astT** types;                   // vfastarr, types of variables.
  th_astT** expr;                    // vfastarr, expression variables should evaluate to.
  th_nameT* vars;                    // vfastarr, variable IDs themselves.
} th_ast__declarationT;

// one for each possible representation an AST node takes.
typedef enum{
  TH_AST__ID,
  TH_AST__IF,
  TH_AST__FOR,
  TH_AST__DEFER,
  TH_AST__WHILE,
  TH_AST__SWITCH,
  TH_AST__UNARY,
  TH_AST__BINARY,
  TH_AST__FUNCALL,
  TH_AST__PROGRAM,
  TH_AST__DECLARATION,
} th_ast_typeT;

struct th_astS{
  th_tokT op;
  th_fposT line;
  th_fposT offset;
// tagged unions in C would also reduce how much one has to write -_-...
  th_ast_typeT type;
  union{
    th_nameT             id;           // TH_TOK__NAME, TH_TOK__VALUE, TH_TOK__CHAR, TH_TOK__STRING.
    th_ast__ifT          _if;          // if statements, ternary if.
    th_ast__forT         _for;         // for statements.
    th_ast__deferT       _defer;       // defer blocks.
    th_ast__whileT       _while;       // while statements.
    th_ast__switchT      _switch;      // switch statements.
    th_ast__unaryT       _unary;       // unary ops.
    th_ast__binaryT      _binary;      // binary ops.
    th_ast__funcallT     _funcall;     // function call.
    th_ast__programT     program;      // all of the program.
    th_ast__declarationT _declaration; // variable declarations.
  } data;
};

// initialises abstract syntax tree normally.
// does not touch internals.
static th_astT* th_ast_init__weak(
  const th_tokT op, const th_fposT line, const th_fposT offset,
  const th_ast_typeT type
){
  th_astT* const restrict node = calloc(1, sizeof(*node));

  node->op = op;
  node->line = line;
  node->offset = offset;
  node->type = type;

  return node;
}

// node->data initialised by _whoever receives it_, although some minor work done here.
// automatically sets *reference to node when not NULL.
static th_astT* th_ast_init(
  const th_tokT op, const th_fposT line, const th_fposT offset,
  const th_ast_typeT type
){
  th_astT* const restrict node = th_ast_init__weak(op, line, offset, type);

  switch(type){
    case TH_AST__DEFER:
      node->data._defer.code = vfastarr_init(sizeof(*node->data._defer.code));
      break;
    case TH_AST__WHILE:
      node->data._while.code = vfastarr_init(sizeof(*node->data._while.code));
      break;
    case TH_AST__SWITCH:
      node->data._switch.cases = vfastarr_init(sizeof(*node->data._switch.cases));
      break;
    case TH_AST__FUNCALL:
      node->data._funcall.args = vfastarr_init(sizeof(*node->data._funcall.args));
      break;
    case TH_AST__PROGRAM:
      node->data.program.program = vfastarr_init(sizeof(*node->data.program.program));
      break;
    case TH_AST__DECLARATION:
      node->data._declaration.types = vfastarr_init(sizeof(*node->data._declaration.types));
      node->data._declaration.expr = vfastarr_init(sizeof(*node->data._declaration.expr));
      node->data._declaration.vars = vfastarr_init(sizeof(*node->data._declaration.vars));
      break;
    default: break;
  }

  return node;
}

static th_astT* th_ast_init_id(const th_nameT id, const th_fposT line, const th_fposT offset){
  th_astT* const restrict node = th_ast_init__weak(TH_TOK__NAME, line, offset, TH_AST__ID);
  node->data.id = id;
  return node;
}

// id id & 1, makes id ast node out of it.
// otherwise returns id casted to astT.
static th_astT* th_ast_make_id(const th_nameT id, const th_fposT line, const th_fposT offset){
  if(!(id & 1)) return (th_astT*)id;
  return th_ast_init_id(id, line, offset);
}

static th_astT* th_ast_clone__recursive(th_astT* const restrict src);

static th_astT** th_ast_clone__array(th_astT** const restrict src){
  if(!src) return NULL;

  const size_t c_src = vfastarr_elcnt(src, sizeof(*src));
  th_astT** const restrict dst = vfastarr_init_explicit(c_src, c_src, sizeof(*src));

  for(size_t i = 0; i < c_src; i++)
    dst[i] = th_ast_clone__recursive(src[i]);

  return dst;
}

static th_astT* th_ast_clone__recursive(th_astT* const restrict src){
  th_astT* const restrict node = malloc(sizeof(*node));

  node->op = src->op;
  node->line = src->line;
  node->offset = src->offset;
  node->type = src->type;

  switch(src->type){
    case TH_AST__ID:
      node->data.id = src->data.id;
      break;
    case TH_AST__IF:
      node->data._if.condition = th_ast_clone__recursive(src->data._if.condition);
      node->data._if.success = th_ast_clone__recursive(src->data._if.success);
      node->data._if.failure = th_ast_clone__recursive(src->data._if.failure);
      break;
    case TH_AST__FOR:
      node->data._for.init = th_ast_clone__recursive(src->data._for.init);
      node->data._for.condition = th_ast_clone__recursive(src->data._for.condition);
      node->data._for.update = th_ast_clone__recursive(src->data._for.update);
      node->data._for.code = th_ast_clone__recursive(src->data._for.code);
      break;
    case TH_AST__DEFER:
      node->data._defer.code = th_ast_clone__array(src->data._defer.code);
      break;
    case TH_AST__WHILE:
      node->data._while.condition = th_ast_clone__recursive(src->data._while.condition);
      node->data._while.code = th_ast_clone__array(src->data._while.code);
      break;
    case TH_AST__SWITCH:
      node->data._switch.cases = th_ast_clone__array(src->data._switch.cases);
      break;
    case TH_AST__UNARY:
      node->data._unary.src = th_ast_clone__recursive(src->data._unary.src);
      break;
    case TH_AST__BINARY:
      node->data._binary.s0 = th_ast_clone__recursive(src->data._binary.s0);
      node->data._binary.s1 = th_ast_clone__recursive(src->data._binary.s1);
      break;
    case TH_AST__FUNCALL:
      node->data._funcall.fun = th_ast_clone__recursive(src->data._funcall.fun);
      node->data._funcall.args = th_ast_clone__array(src->data._funcall.args);
      break;
    case TH_AST__PROGRAM:
      node->data.program.program = th_ast_clone__array(src->data.program.program);
      break;
    case TH_AST__DECLARATION: 
      node->data._declaration.types = th_ast_clone__array(src->data._declaration.types);
      node->data._declaration.expr = th_ast_clone__array(src->data._declaration.expr);
      node->data._declaration.vars = vfastarr_clone(src->data._declaration.vars);
      break;
  }

  return node;
}

static th_astT* th_ast_clone(th_astT* const restrict src){
  return th_ast_clone__recursive(src);
}

static void th_ast_destroy(th_astT* const restrict node);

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
      th_ast_destroy__array(node->data._defer.code);
      break;
    case TH_AST__WHILE:
      th_ast_destroy(node->data._while.condition);
      th_ast_destroy__array(node->data._while.code);
      break;
    case TH_AST__SWITCH:
      th_ast_destroy__array(node->data._switch.cases);
      break;
    case TH_AST__UNARY:
      th_ast_destroy(node->data._unary.src);
      break;
    case TH_AST__BINARY:
      th_ast_destroy(node->data._binary.s0);
      th_ast_destroy(node->data._binary.s1);
      break;
    case TH_AST__FUNCALL:
      th_ast_destroy(node->data._funcall.fun);
      th_ast_destroy__array(node->data._funcall.args);
      break;
    case TH_AST__PROGRAM:
      th_ast_destroy__array(node->data.program.program);
      break;
    case TH_AST__DECLARATION:
      th_ast_destroy__array(node->data._declaration.types);
      th_ast_destroy__array(node->data._declaration.expr);
      vfastarr_destroy(node->data._declaration.vars);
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
      th_ast_destroy_section__array(node->data._defer.code, target);
      break;
    case TH_AST__WHILE:
      th_ast_destroy_section(node->data._while.condition, target);
      th_ast_destroy_section__array(node->data._while.code, target);
      break;
    case TH_AST__SWITCH:
      th_ast_destroy_section__array(node->data._switch.cases, target);
      break;
    case TH_AST__UNARY:
      th_ast_destroy_section(node->data._unary.src, target);
      break;
    case TH_AST__BINARY:
      th_ast_destroy_section(node->data._binary.s0, target);
      th_ast_destroy_section(node->data._binary.s1, target);
      break;
    case TH_AST__FUNCALL:
      th_ast_destroy_section(node->data._funcall.fun, target);
      th_ast_destroy_section__array(node->data._funcall.args, target);
      break;
    case TH_AST__PROGRAM:
      th_ast_destroy_section__array(node->data.program.program, target);
      break;
    case TH_AST__DECLARATION:
      th_ast_destroy_section__array(node->data._declaration.types, target);
      th_ast_destroy_section__array(node->data._declaration.expr, target);
      vfastarr_destroy(node->data._declaration.vars);
      break;
  }
  free(node);
}

static bool th_ast_equal(const th_astT* ast0, const th_astT* ast1){
  return true;
}

#endif
