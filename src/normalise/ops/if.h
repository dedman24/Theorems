#ifndef TH_NORMALISE_OPS_IF_H_INCLUDED
#define TH_NORMALISE_OPS_IF_H_INCLUDED

#include "_rtype.h"
#include "arity.h"
#include "_includes.h"
#include "../../typecheck/ops/_basic.h"

static th_normalise_rT th_normalise_if(
  th_astT* const restrict node, th_variable_ctxT* const restrict variables,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_normalise_rT condition = th_normalise__backend(node->data._if.condition, variables, path, err);

  th_variableT* const result = th_ast_ubst_search(variables->_if, condition.ast);
  if(!result)
    th_error_report__str_type(TH_ERROR__TYPE_UNARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, th_tok_strings[node->op], condition.ast);
  th_normalise_rT e_cond = th_normalise_funcall(result->internal.canonical, result->type, condition, variables, path, err);
  th_normalise_rT evaled =
    th_typecheck_compatible__ast(e_cond.ast, th_type__var->internal.canonical, variables)?
      th_normalise__backend(node->data._if.success, variables, path, err):
      th_normalise__backend(node->data._if.failure, variables, path, err);

  th_normalise_r_destroy(evaled);
  th_normalise_r_destroy(condition);

  return evaled;
}

#endif
