#ifndef TH_TYPECHECK_DISPATCH_H_INCLUDED
#define TH_TYPECHECK_DISPATCH_H_INCLUDED

// gets type to dispatch operation on.

#include "../common/_common.h"

typedef enum{
  TH_DISPATCH__I8,
  TH_DISPATCH__I16,
  TH_DISPATCH__I32,
  TH_DISPATCH__I64,

  TH_DISPATCH__U8,
  TH_DISPATCH__U16,
  TH_DISPATCH__U32,
  TH_DISPATCH__U64,
} th_typecheck_dispatchE;

// TODO: implement dispatch handling.
static th_typecheck_dispatchE th_typecheck_dispatch_get(th_astT* restrict ast_type){
  return TH_DISPATCH__I32;
}

#endif
