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
    if(!expr){
      if(type) th_ast_destroy(type);
      return NULL;
    } 
  }
  if(!type && !expr){
    th_error_report(TH_ERROR__EXPECTED_IDENTIFIER, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    return NULL;
  }
  else if(!type) type = expr;
  else if(expr && !th_typecheck_compatible__ast(type, expr, tc)){
    th_error_report(TH_ERROR__EXPECTED_IDENTIFIER, TH_ERROR__COMPILER, path, node->line, node->offset, err);
    th_ast_destroy(type);
    th_ast_destroy(expr);
    return NULL;
  }

  th_variableT* const restrict v_normalised = th_normalise(type, tc->variables, path, err);

  node->data._declaration.var->type = v_normalised;
// CASES:
//  type XOR expr exist -> destroy one, check that the latter is not equal to the former.
  th_ast_destroy(type);
  if(expr != type) th_ast_destroy(expr);
  return th_ast_acquire(v_normalised->internal);
}

#endif
