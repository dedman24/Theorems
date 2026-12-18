#ifndef TH_TYPECHECK_OPS_CTX_H_INCLUDED
#define TH_TYPECHECK_OPS_CTX_H_INCLUDED

#include "../../common/_common.h"

typedef struct{
  th_variable_ctxT* variables;
} th_typecheckerT;

static void th_typechecker_init(th_typecheckerT* const restrict tc, th_variable_ctxT* const restrict variables){
  tc->variables = variables;
}

static void th_typechecker_destroy(th_typecheckerT* const restrict tc){
;
}

#endif
