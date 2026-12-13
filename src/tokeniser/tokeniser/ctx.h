#ifndef TH_TOKENISER_CTX_H_INCLUDED
#define TH_TOKENISER_CTX_H_INCLUDED

// tokeniser ctx fwd declarations.

#include "../../common/tok.h"
#include "../../common/err/err.h"
#include "../../common/linking/rc.h"

typedef struct th_tokeniserS th_tokeniserT;

static const char* th_tokeniser_dispatch(
  const char* restrict code, const th_tokT tok, const size_t len, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
);

static void th_tokeniser_dispatch__ast(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
);

#endif
