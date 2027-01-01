#ifndef TH_TYPECHECK_H_INCLUDED
#define TH_TYPECHECK_H_INCLUDED

// implements typechecking.
// we need to _formalise this as much as possible_.

// save for `let`, `const`, each operation is a function.
// typechecking is just checking that each AST node is well-typed, with different behaviour and definitions as to what this entails for each operation.
// binary/unary operators: that both sides are well-typed and that the two types of the equation have an operator defined between them.
// let statements:

#include "ops/_ctx.h"
#include "ops/_ops.h"                       // various operations.
#include "ops/_include.h"                   // important includes.

// returns type of node.
static th_astT* th_typecheck__ast(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(node->cached_type)
    return th_ast_acquire(node->cached_type);

  th_astT* result;
  switch(node->type){
    case TH_AST__DECLARATION: result = th_typecheck_declaration(node, tc, path, err); break;
    case TH_AST__PROGRAM:
      const size_t c_program = vfastarr_elcnt(node->data.program.program, sizeof *node->data.program.program);
      for(size_t i = 0; i < c_program; i++){
        result = th_typecheck__ast(node->data.program.program[i], tc, path, err);
        if(!result) NULL;     // TODO: handle this edge case.
      }
      break;
    case TH_AST__BINARY: result = th_typecheck_binary(node, tc, path, err); break;
    case TH_AST__UNARY: result = th_typecheck_unary(node, tc, path, err); break;
    case TH_AST__IF: result = th_typecheck_if(node, tc, path, err); break;
    case TH_AST__ID: result = th_ast_acquire(th_variable_search(tc->variables, node->data.id)->type); break;
  }

  node->cached_type = th_ast_acquire(result);
  return result;
}

static bool th_typecheck(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_typecheckerT tc; th_typechecker_init(&tc, variables);
  th_astT* const result = th_typecheck__ast(node, &tc, path, err);
  const bool is_well_typed = result != NULL;
  if(result)
    th_ast_destroy(result);
  th_typechecker_destroy(&tc);
  return is_well_typed;
}

#endif
