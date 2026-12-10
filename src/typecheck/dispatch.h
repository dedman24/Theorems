#ifndef TH_TYPECHECK_DISPATCH_H_INCLUDED
#define TH_TYPECHECK_DISPATCH_H_INCLUDED

// gets type to dispatch operation on.

#include "../common/_common.h"

typedef enum{
  TH_DISPATCH__I,
  TH_DISPATCH__U,
  TH_DISPATCH__F
} th_typecheck_dispatchE;

// TODO: implement dispatch handling.
static th_typecheck_dispatchE th_typecheck_dispatch_get(th_astT* restrict ast_type){
  return TH_DISPATCH__I;
}

#endif
