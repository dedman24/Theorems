#ifndef TH_INTERPRETER_H_INCLUDED
#define TH_INTERPRETER_H_INCLUDED

//#include "ops/_ops.h"             // operations.
#include "../common/_common.h"    // variable ctx & more.

// recursively interprets ast pointed by program.
// returns single th_variableT that holds type of expression.
static th_variableT* th_normalise(th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
//  switch(node->type){
//    case TH_AST__PROGRAM:
//      const size_t c_program = vfastarr_elcnt(node->data.program.program, sizeof(*node->data.program.program));
//      th_variableT* result;
//    // temporary measure: a program's output is what each line evaluates to. useful for current REPL, little else. perhaps make it return NULL.
//      for(size_t i = 0; i < c_program; i++){
//        result = th_normalise(node->data.program.program[i], variables, path, err);
//        if(i != c_program - 1 && result && result->state & TH_VARSTATE__FREEALL)
//          th_variable_destroy(result);
//      }
//      return result;
//    case TH_AST__BINARY:
//    case TH_AST__UNARY:
//      return th_ast__functions[node->op](node, variables, path, err);
//    case TH_AST__ID:
//      return th_op__name(node, variables, path, err);
//    case TH_AST__DECLARATION:
//      return th_op__declaration(node, variables, path, err);
//    case TH_AST__IF:
//      return th_op__if(node, variables, path, err);
//    default:
//      fprintf(stderr, "ERROR: option %d not currently implemented.\n", node->type);
//      return NULL;
//  }
  return NULL;
}

#endif
