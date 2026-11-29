#ifndef TH_TOKENISER_H_INCLUDED
#define TH_TOKENISER_H_INCLUDED

#include "ops/_ops.h"               // tokeniser ops.
#include "tokeniser/ctx.h"          // interpreter ctx.
#include "../common/_common.h"      // tokens et cetera.

// stdlib includes.
#include "stddef.h"                 // for size_t.
#include "string.h"                 // for string manipulation functions.

// path   ~ file path itself.
// s_path ~ length of path excluding actual filename.
// err    ~ error ctx struct holding all reported during compilation.
static void th_tokenise__single(
  const char* restrict code, th_tokeniserT* const restrict ctx,
  rcT* const restrict path, th_error_ctxT* const restrict err
);

// tokenises code pointed at by 'code' variable.
static void th_tokenise__single(
  const char* restrict code, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  while(*code){
    size_t len;
    const th_tokT tok = th_tok(code, &len);
    code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
  }
}

static th_outputT th_tokenise(
  const char* restrict code, const char* const restrict path,
  th_variable_ctxT** const restrict variables, th_error_ctxT* const restrict err
){
  rcT* const restrict rc_path = rc_make(path);
  th_tokeniserT tokeniser; th_tokeniser_init(&tokeniser);

  th_tokenise__single(code, &tokeniser, rc_path, err);
  th_outputT tokenised = th_tokeniser_destroy(&tokeniser, variables, err, rc_path);
  rc_disown(rc_path);
// result of tokenisation.
  return tokenised;
}

// tokeniser function to use specifically with the REPL.
// accepts explicit tokeniser ctx, doesn't destroy it.
// invalidates tokenised still.
static th_outputT th_tokenise__repl(
  const char* restrict code, const char* const restrict path, 
  th_tokeniserT* const restrict tokeniser, th_error_ctxT* const restrict err
){
  rcT* const restrict rc_path = rc_make(path);

  th_tokenise__single(code, tokeniser, rc_path, err);
  rc_disown(rc_path);

  return th_tokeniser_scope_program_extract(&tokeniser->scope);
}

#endif
