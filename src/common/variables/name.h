#ifndef TH_COMMON_VARIABLE_NAME_H_INCLUDED
#define TH_COMMON_VARIABLE_NAME_H_INCLUDED

#include "variables.h"
#include "../../tokeniser/tokeniser/scope/scope.h"

static th_nameT th_variable_name(th_variable_ctxT* restrict ctx, th_tokeniser_scopeT* const restrict scope){
  return (ctx->id_name += 2) | (th_tokeniser_scope_countof(scope) - 1 << 32);
}

#endif
