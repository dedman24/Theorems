#ifndef TH_NORMALISE_INCLUDES_H_INCLUDED
#define TH_NORMALISE_INCLUDES_H_INCLUDED

#include "_rtype.h"
#include "../../common/_common.h"

static th_normalise_rT th_normalise__backend(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
);

#endif
