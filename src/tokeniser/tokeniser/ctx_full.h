#ifndef TH_TOKENISER_CTX_FULL_H_INCLUDED
#define TH_TOKENISER_CTX_FULL_H_INCLUDED

// ughhh I hate C so much I love it.

#include "ctx.h"
#include "scope/scope.h"
#include "../../common/linking/vfastbst/vfastbst_rc.h"

struct th_tokeniserS{
  th_variable_ctxT* variables;       // variable data.
  th_tokeniser_scopeT scope;         // scope data.
  vfastbst_strT immed;                // raw immediates, have no scope.
  vfastbst_rcT files;

  th_fposT line;
  th_fposT offset;
};

#endif
