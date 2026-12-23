#ifndef TH_NORMALISE_INCLUDES_H_INCLUDED
#define TH_NORMALISE_INCLUDES_H_INCLUDED

#include "../../common/_common.h"

static th_astT* th_normalise(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
);

#endif
