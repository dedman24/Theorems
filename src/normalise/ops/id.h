#ifndef TH_NORMALISE_OPS_ID_H_INCLUDED
#define TH_NORMALISE_OPS_ID_H_INCLUDED

#include "_includes.h"

static th_normalise_rT th_normalise_id(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_variableT* const restrict var = th_variable_search(variables, node->data.id);
// variable is const, one knows its contents already.
  if(var->state & TH_VARSTATE__CONST)
    return th_normalise_r_make(th_variable_internal_canonise(&var->internal), TH_NORM__NONE);
// var is not const, therefore computation gets stuck. returns itself.
// 'itself' is smth else when `varstate` has `TH_VARSTATE__FUNCTION` set.
  if(var->state & TH_VARSTATE__FUNCTION)
    return th_normalise_r_make(th_ast_init_id(var->replacement, node->line, node->offset, NULL), TH_NORM__STUCK);
  return th_normalise_r_make(node, TH_NORM__SELF | TH_NORM__STUCK);
}

#endif
