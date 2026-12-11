#ifndef TH_TYPECHECK_INCLUDE_H_INCLUDED
#define TH_TYPECHECK_INCLUDE_H_INCLUDED

#include "_ctx.h"
#include "../../common/_common.h"

static th_variableT* th_typecheck__ast(
  const th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
);

#endif
