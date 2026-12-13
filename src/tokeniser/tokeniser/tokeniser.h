#ifndef TH_TOKENISER_TOKENISER_H_INCLUDED
#define TH_TOKENISER_TOKENISER_H_INCLUDED

// all data about the tokeniser ctx & ops.

#include "ctx.h"
#include "name.h"
#include "ctx_full.h"
#include "scope/scope.h"

static void th_tokeniser_init(th_tokeniserT* const restrict tokeniser){
  th_tokeniser_scope_init(&tokeniser->scope);
  tokeniser->variables = th_variable_ctx_init(NULL, &tokeniser->scope);
  tokeniser->immed = VFASTBST_STR_INIT;
  tokeniser->files = VFASTBST_RC_INIT;

  tokeniser->line = 0;
  tokeniser->offset = 0;
}

// tokeniser ctx always assumed to be statically allocated.
// tokeniser ~ must not be NULL.
// variables ~ may be NULL.
// err ~ may be NULL.
// path ~ may be NULL.
static th_outputT th_tokeniser_destroy(
  th_tokeniserT* const restrict tokeniser,  th_variable_ctxT** variables,
  th_error_ctxT* const restrict err, rcT* const restrict path
){
  if(variables) *variables = tokeniser->variables;
  else th_variable_ctx_destroy(tokeniser->variables, true);

  vfastbst_str_destroy(&tokeniser->immed);
  vfastbst_rc_destroy(&tokeniser->files);
  return th_tokeniser_scope_destroy(&tokeniser->scope);
}

#endif
