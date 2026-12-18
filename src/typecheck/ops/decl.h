#ifndef TH_TYPECHECK_OPS_DECL_H_INCLUDED
#define TH_TYPECHECK_OPS_DECL_H_INCLUDED

#include "_include.h"

static th_astT* th_typecheck_declaration(
  th_astT* const restrict node, th_typecheckerT* const restrict tc,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* type = NULL;
  if(node->data._declaration.type){
    type = th_typecheck__ast(node->data._declaration.type, tc, path, err);
    if(!type) return NULL;
  }
  th_astT* expr = NULL;
  if(node->data._declaration.expr){
    expr = th_typecheck__ast(node->data._declaration.expr, tc, path, err);
    if(!expr) return NULL;
  }
  if(!type && !expr){
    th_error_report(TH_ERROR__EXPECTED_IDENTIFIER, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    return NULL;
  }
  else if(!type) type = expr;
  else if(expr && !th_typecheck_compatible__ast(type, expr, tc)){
    th_error_report(TH_ERROR__EXPECTED_IDENTIFIER, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    return NULL;
  }

  th_astT* const normalised_type = th_normalise(type, tc->variables, path, err);
  th_variableT* const restrict v_type = th_variable_init(NULL, 0, th_typevar(TH_TYPE__TYPE), TH_VARSTATE__NONE);
  v_type->internal.type = th_ast_acquire(normalised_type);

  node->data._declaration.var->type = v_type;
  return normalised_type;
}

#endif
