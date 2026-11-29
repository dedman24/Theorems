#ifndef TH_INTERPRETER_CTX_H_INCLUDED
#define TH_INTERPRETER_CTX_H_INCLUDED

#include "ast.h"
#include "../common/err/err.h"

static void* th_interpret(const th_astT* const restrict program, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err);

#endif
