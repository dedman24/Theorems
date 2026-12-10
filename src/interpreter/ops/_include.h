#ifndef TH_INTERPRETER_INCLUDE_H_INCLUDED
#define TH_INTERPRETER_INCLUDE_H_INCLUDED

#include "../../common/_common.h"

static th_variableT* th_normalise(th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err);

#endif
