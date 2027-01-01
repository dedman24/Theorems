#ifndef TH_TYPECHECK_OPS_IF_H_INCLUDED
#define TH_TYPECHECK_OPS_IF_H_INCLUDED

#include "arity.h"
#include "_include.h"

static th_astT* th_typecheck_if(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* const success = th_typecheck__ast(node->data._if.success, tc, path, err);
  th_astT* const failure = th_typecheck__ast(node->data._if.failure, tc, path, err);

  if(!th_typecheck_compatible__ast(success,failure, tc->variables))
    th_error_report__str_type_2(TH_ERROR__TYPE_IF, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], success, failure);

  th_ast_deacquire(success);
  th_ast_deacquire(failure);

  th_astT* const condition = th_typecheck__ast(node->data._if.condition, tc, path, err);
  th_variableT* const result = th_ast_ubst_search(tc->variables->_if, condition);
  if(!result)
    th_error_report__str_type(TH_ERROR__TYPE_UNARY, TH_ERROR__COMPILER, path, node->line, node->offset, err, tc->variables, th_tok_strings[node->op], condition);
  return th_typecheck_funcall(result->type, condition, tc, path, err);
}

#endif
