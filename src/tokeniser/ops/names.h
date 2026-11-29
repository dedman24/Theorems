#ifndef TH_TOKENISER_OPS_NAMES_H_INCLUDED
#define TH_TOKENISER_OPS_NAMES_H_INCLUDED

#include "_includes.h"

#include "decl.h"                               // declarations.
#include "qualifs.h"
#include "../../interpreter/ops/typecheck.h"    // typechecking & type-related ops.

// stdlib includes.
#include "alloca.h"

static th_nameT th_tokeniser_op__name_join(
  th_tokeniserT* const restrict tokeniser, const th_nameT name, const th_nameT type,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_nameT combined = th_type__combine(type, name);
  if(combined == TH_TYPE__NONE)
    th_error_report__type_2(
      TH_ERROR__TYPE_UNJOINABLE, TH_ERROR__COMPILER, 
      path, tokeniser->line, tokeniser->offset, err,
      tokeniser->variables,
      th_variable_search(tokeniser->variables, type),
      th_variable_search(tokeniser->variables, name)
    );
  return combined;
}

// save for declarations, always returns code + len.
static const char* th_tokeniser_op__name(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(!th_tokeniser_scope_state_test(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME)){
    th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);
    const th_nameT id = th_name_search(&tokeniser->scope, code, len);
    if(!id)
      th_error_report(TH_ERROR__VALUE_UNDEFINED, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    else
      th_tokeniser_scope_values_push(&tokeniser->scope, id);
    return code + len;
  }

  const th_nameT name = th_name_search(&tokeniser->scope, code, len);
// if spec.var == NULL, variable didn't exist previously. name is in spec.name.
  if(!name)
    return th_tokenise__declarations(tokeniser, code, path, err);
  th_variableT* const var = th_variable_search(tokeniser->variables, name);

  const th_nameT id_prev = th_tokeniser_scope_values_pull(&tokeniser->scope);
  th_variableT* const var_prev = th_variable_search(tokeniser->variables, id_prev);
  if(!th_typecheck_top_lvl_is(TH_TYPE__TYPE, var_prev->type) && !th_typecheck_top_lvl_is(TH_TYPE__QUALIFIER, var_prev->type)){
    th_error_report(TH_ERROR__TOKENISER_ADJACENT_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return code + len;
  }
// prev & ours are both types; we try joining.
  if(th_typecheck_top_lvl_is(TH_TYPE__TYPE, var_prev->type) && th_typecheck_top_lvl_is(TH_TYPE__TYPE, var->type)){
    const th_nameT joined = th_tokeniser_op__name_join(tokeniser, name, id_prev, path, err);
    if(joined != TH_TYPE__NONE)
      th_tokeniser_scope_values_push(&tokeniser->scope, joined);
    return code + len;
  }
  if(
    th_typecheck_top_lvl_is(TH_TYPE__QUALIFIER, var_prev->type) && th_typecheck_top_lvl_is(TH_TYPE__TYPE, var->type) ||
    th_typecheck_top_lvl_is(TH_TYPE__TYPE, var_prev->type) && th_typecheck_top_lvl_is(TH_TYPE__QUALIFIER, var->type)
  ){
    const bool first_isqualif = th_typecheck_top_lvl_is(TH_TYPE__QUALIFIER, var_prev->type);
    const th_nameT name_qual = first_isqualif? id_prev: name;
    const th_nameT name_type = first_isqualif? name: id_prev;
    th_variableT* const var_qual = first_isqualif? var_prev: var;
    th_variableT* const var_type = first_isqualif? var: var_prev;
    const struct th_tokeniser_op__qualifierS result = th_tokeniser_op__qualifier(
      tokeniser,
      name_qual, var_qual,
      name_type, var_type,
      false, path, err
    );
    th_tokeniser_scope_values_push(&tokeniser->scope, result.id);
    return code + len;
  }
  if(
    th_typecheck_top_lvl_is(TH_TYPE__QUALIFIER, var_prev->type) &&
    th_typecheck_top_lvl_is(TH_TYPE__QUALIFIER, var->type)
  ){
    const th_nameT compound = th_tokeniser_op__make_compound_qualifier(
      tokeniser,
      id_prev, var_prev, name,
      path, err
    );
    th_tokeniser_scope_values_push(&tokeniser->scope, compound);
    return code + len;
  }
// if code reaches this point, both current & prev variables exist, but:
//  !(both are types)
//  !(both are qualifs)
//  !(one is a qualif && the other is a type)
// therefore, the two names are:
//  defined variables.
//  adjacent.
// both of which are invalid.
  th_error_report(TH_ERROR__TOKENISER_ADJACENT_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
  return code + len;
}

static void th_tokeniser_op__value(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(th_tokeniser_scope_state_test(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME))
    th_error_report(TH_ERROR__TOKENISER_ADJACENT_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
  else
    th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);

  const th_nameT value = th_value_add(code, len, tokeniser, err, path, tokeniser->line, tokeniser->offset);
  th_tokeniser_scope_values_push(&tokeniser->scope, value);
}

static void th_tokeniser_op__char(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(th_tokeniser_scope_state_test(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME))
    th_error_report(TH_ERROR__TOKENISER_ADJACENT_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
  else
    th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);

  const th_nameT character = th_char_add(code, len, tokeniser, err, path, tokeniser->line, tokeniser->offset);
  th_tokeniser_scope_values_push(&tokeniser->scope, character);
}

static void th_tokeniser_op__string(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(th_tokeniser_scope_state_test(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME))
    th_error_report(TH_ERROR__TOKENISER_ADJACENT_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
  else
    th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);

  const th_nameT string = th_string_add(code, len, tokeniser, err, path, tokeniser->line, tokeniser->offset);
  th_tokeniser_scope_values_push(&tokeniser->scope, string);
}

#endif
