#ifndef TH_NORMALISE_OPS_ID_H_INCLUDED
#define TH_NORMALISE_OPS_ID_H_INCLUDED

#include "_includes.h"

static th_variableT* th_normalise_id(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const restrict var = th_variable_search(variables, node->id);
// normalisation on non-const variables cannotbe performed.
  if(!(var->state & TH_VARSTATE__CONST))
    th_error_report__str_size(TH_ERROR__EXPECTED_CONST, TH_ERROR__COMPILER, path, node->line, node->offset, err, var->name, var->s_name);

  th_variableT* const internals = th_normalise__backend(var->internal, variables, path, err);

  node->cached_norm = internals;
  return internals;
}

#endif
