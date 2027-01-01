#ifndef TH_TYPECHECK_OPS_BASIC_H_INCLUDED
#define TH_TYPECHECK_OPS_BASIC_H_INCLUDED

#include "../../common/_common.h"

static bool th_typecheck_compatible__ast(const th_astT* const a0, const th_astT* const a1, th_variable_ctxT* const restrict variables){
  return true;
}

static bool th_typecheck_compatible(const th_variableT* const v0, const th_variableT* const v1, th_variable_ctxT* const restrict variables){
  if(v0 == v1) return true;
// can typechecking ask for the compatibility of two non-canonical forms?
  if(v0->internal.canonical && v0->internal.canonical == v1->internal.canonical) return true;
// TODO: add proper type comparison algorithm here.
  return th_typecheck_compatible__ast(v0->internal.canonical, v1->internal.canonical, variables);
}

#endif
