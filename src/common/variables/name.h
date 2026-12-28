#ifndef TH_COMMON_VARIABLES_NAME_H_INCLUDED
#define TH_COMMON_VARIABLES_NAME_H_INCLUDED

#include "variables.h"
#include "../../tokeniser/tokeniser/scope/ctx.h"

// upper half of nameT is just the scope the variable comes from.
// this is to construct `lvl_scope` in `th_ast_init_id`.

// calling with 'scope' set to 'NULL' will have the scope level be 0.
static th_nameT th_variable_name(th_variable_ctxT* restrict ctx, th_tokeniser_scopeT* const restrict scope){
  return (ctx->id_name += 2) | (scope? th_tokeniser_scope_countof(scope) - 1 << 32: 0);
}

#endif
