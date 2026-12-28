#ifndef TH_TYPECHECK_INCLUDE_H_INCLUDED
#define TH_TYPECHECK_INCLUDE_H_INCLUDED

#include "_ctx.h"
#include "../../common/_common.h"
#include "../../normalise/normalise.h"

// general rule of when to use th_ast_acquire or not:
//  obtained from th_typecheck__ast -> not necessary.
//  obtained from anything else -> unsafe not to do so.

static th_astT* th_typecheck__ast(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
);

static bool th_typecheck_compatible__ast(const th_astT* const a0, const th_astT* const a1, th_typecheckerT* const restrict tc){
  return true;
}

static bool th_typecheck_compatible(const th_variableT* const v0, const th_variableT* const v1, th_typecheckerT* const restrict tc){
  if(v0 == v1) return true;
// can typechecking ask for the compatibility of two non-canonical forms?
  if(v0->internal.canonical && v0->internal.canonical == v1->internal.canonical) return true;
// TODO: add proper type comparison algorithm here.
  return th_typecheck_compatible__ast(v0->internal.canonical, v1->internal.canonical, tc);
}

#endif
