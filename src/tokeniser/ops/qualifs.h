#ifndef TH_TOKENISER_OPS_QUALIFS_H_INCLUDED
#define TH_TOKENISER_OPS_QUALIFS_H_INCLUDED

#include "_includes.h"
#include "../../interpreter/ops/typecheck.h"

struct th_tokeniser_op__qualifierS{
  th_nameT id;
  th_variableT* var;
};

// combines type & qualifier to produce new qualified type name.
static struct th_tokeniser_op__qualifierS th_tokeniser_op__qualifier(
  th_tokeniserT* const restrict tokeniser,
  const th_nameT qual, th_variableT* const restrict var_qual,
  const th_nameT type, th_variableT* const restrict var_type,
  const bool return_var,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// algorithm:
//  construct type name.
//  search for type ~ return if it exists.
//  clone type variable.
//  modify tree by adding fcall to our qualifier.
//  return new type name.
// throughout this we possibly update `tokeniser->d_state.type` accordingly.

// structure of type name:
// TH_NAME_PFIX__TYPE underlying_type_nameT " " "space-separated qualifiers".
  size_t s_qualif_name;
  char* qualif_name = th_qualif_str_construct(NULL, var_qual, qual, tokeniser->variables, &s_qualif_name);

  size_t s_type_name = 1 + sizeof(th_nameT) + var_type->s_name + 1 + s_qualif_name;
  char* const restrict type_name = malloc(s_type_name);
  type_name[0] = TH_NAME_PFIX__TYPE;
  *(th_nameT*)(type_name + 1) = type;
  memcpy(type_name + 1 + sizeof(th_nameT), var_type->name, var_type->s_name);
  type_name[1 + sizeof(th_nameT) + var_type->s_name] = ' ';
  memcpy(type_name + 1 + sizeof(th_nameT) + var_type->s_name + 1, qualif_name, s_qualif_name);
  vfastarr_destroy(qualif_name);

  const th_nameT seek = th_name_search(&tokeniser->scope, type_name, s_type_name);
  if(seek){
    th_variableT* const var_seek = return_var? th_variable_search(tokeniser->variables, seek): NULL;
    return (struct th_tokeniser_op__qualifierS){ .id = seek, .var = var_seek };
  }

  const th_nameT id_qualified = th_variable_name(tokeniser->variables);
  th_variableT* const restrict qualified = th_variable_add(
    tokeniser->variables,
    id_qualified,
    type_name, s_type_name,
    var_type->type,
    var_type->state | TH_VARSTATE__FREENAME
  );

  qualified->internal.type = th_type__internal_clone(var_type->internal.type);
  th_type__ast_init(qualified, qual);

  return (struct th_tokeniser_op__qualifierS){ .id = id_qualified, .var = qualified };
}

// returns 0 if none can be found otherwise respective qualifier ID.
static th_nameT th_tok__get_qualif_id(const th_tokT tok){
  return 
    tok == TH_TOK__STAR?      TH_QUALIFIER__PTR:
    tok == TH_TOK__AMPERSAND? TH_QUALIFIER__REF:
    0;
}

// tries to qualify using those qualifiers that specify a different type.
static bool th_tokeniser__operand_qualifs(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_nameT qualifier = th_tok__get_qualif_id(tok);
  if(!qualifier)
    return false;

  const th_nameT name_top = th_tokeniser_scope_values_top(&tokeniser->scope);
  if(!name_top)
    return false;
  th_variableT* const restrict var_top = th_variable_search(tokeniser->variables, name_top);
  if(!th_typecheck_top_lvl_is(TH_TYPE__TYPE, var_top->type))  // only valid on types.
    return false;
// NOTE: possibly remove tokeniser seek, add similar mechanism to th_typevar.
  th_variableT* const restrict var_qualifier = th_variable_search(tokeniser->variables, qualifier);

  const struct th_tokeniser_op__qualifierS qualif = th_tokeniser_op__qualifier(tokeniser, qualifier, var_qualifier, name_top, var_top, false, path, err);
  th_tokeniser_scope_values_top_write(&tokeniser->scope, qualif.id);
  return true;
}

#endif
