#ifndef TH_TYPECHECK_H_INCLUDED
#define TH_TYPECHECK_H_INCLUDED

// implements typechecking.
// we need to _formalise this as much as possible_.

#include "dispatch.h"                       // dispatch handling.
#include "../common/_common.h"

static bool th_typecheck(const th_astT* const restrict node, th_variable_ctxT* const restrict variables){
  switch(node->type){
    case TH_AST__PROGRAM:
    case TH_AST__BINARY:
    case TH_AST__UNARY:
    default:
      fprintf(stderr, "ERROR: option not currently implemented.\n");
      return NULL;
  }
  return true;
}

#endif
