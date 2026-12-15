#ifndef TH_TYPECHECK_H_INCLUDED
#define TH_TYPECHECK_H_INCLUDED

// implements typechecking.
// we need to _formalise this as much as possible_.

// save for `let`, `const`, each operation is a function.
// typechecking is just checking that each AST node is well-typed, with different behaviour and definitions as to what this entails for each operation.
// binary/unary operators: that both sides are well-typed and that the two types of the equation have an operator defined between them.
// let statements:

#include "dispatch.h"                       // dispatch handling.
#include "ops/_ctx.h"
#include "ops/_ops.h"                       // various operations.
#include "ops/_include.h"                   // important includes.

// returns type of node.
static th_astT* th_typecheck__ast(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// type caching to make tc faster :DDD.
  if(node->cached_type){
    if(node->cached_type == th_typevar(TH_TYPE__VOID))      // `void` used as placeholder for error types, since it has no inhabitants.
      return NULL;
    return node->cached_type->internal.type->tree;
  }

  switch(node->type){
    case TH_AST__DECLARATION:
      return th_typecheck_declaration(node, tc, path, err);
    case TH_AST__PROGRAM:
      const size_t c_program = vfastarr_elcnt(node->data.program.program, sizeof *node->data.program.program);
      th_astT* last = NULL;
      for(size_t i = 0; i < c_program; i++){
        last = th_typecheck__ast(node->data.program.program[i], tc, path, err);
        if(!last){
          node->cached_type = th_typevar(TH_TYPE__VOID);
          return NULL;
        }
      }
      return last;
    case TH_AST__BINARY:
      return th_typecheck_binary(node, tc, path, err);
    case TH_AST__UNARY:
      return th_typecheck_unary(node, tc, path, err);
    case TH_AST__ID:
      return th_variable_search(tc->variables, node->data.id)->type->internal.type->tree;
    default:
      fprintf(stderr, "ERROR: option not currently implemented.\n");
      return NULL;
  }
}

static bool th_typecheck(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_typecheckerT tc; th_typechecker_init(&tc, variables);
  const bool is_well_typed = th_typecheck__ast(node, &tc, path, err) != NULL;
  th_typechecker_destroy(&tc);
  return is_well_typed;
}

#endif
