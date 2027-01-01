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

#endif
