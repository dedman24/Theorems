#ifndef TH_COMMON_VARIABLES_H_INCLUDED
#define TH_COMMON_VARIABLES_H_INCLUDED

// handles variables, variable ctx.

#include "ctx.h"                                  // important data types.
#include "../tok.h"                               // th__representation_tokT.
#include "../ast/ctx.h"                           // abstract syntax tree stuff.
#include "../linking/rc.h"                        // reference-counted strings.
#include "../linking/vfastarr.h"                  // vfastarr functions.
#include "../../tokeniser/tokeniser/scope/ctx.h"  // tokeniser scope.


static th_nameT th_variable_name(th_variable_ctxT* restrict ctx, th_tokeniser_scopeT* const restrict scope);

// stdlib includes.
#include "stddef.h"         // size_t, NULL.
#include "stdlib.h"         // malloc, free.

// some day you'll realise that everything here sux.
// some day we'll all be fine, consumed by the dust...

// does not initialise 'internal' field.
static th_variableT* th_variable_init(
  const char* const restrict name, const size_t s_name,
  th_astT* const restrict type, const th_variable_stateT state
){
  th_variableT* const restrict var = malloc(sizeof(*var));

  var->name = name;
  var->s_name = s_name;
  var->type = th_ast_acquire(type);
  var->state = state;
  var->internal = TH_VARIABLE_INTERNAL_INITIALISER;

  return var;
}

static void th_variable_destroy(th_variableT* const restrict real){
  if(real->state & TH_VARSTATE__FREENAME) free((void*)real->name);
  th_variable_internal_destroy(real->internal);
  th_ast_destroy(real->type);
  free(real);
}

static void th_variable_destroy__rht(vfastrht_objT* const restrict var){
  th_variableT* const restrict real = (th_variableT*)var;
  if(real->state & TH_VARSTATE__FREENAME) free((void*)real->name);
  th_variable_internal_destroy(real->internal);
  th_ast_destroy(real->type);
  free(real);
}

static void th_variable_ctx_destroy(th_variable_ctxT* const restrict ctx, const bool freectx){
  vfastrht_table_destroy(ctx->correspondences, th_variable_destroy__rht);

  for(size_t i = 0; i < sizeof(ctx->b_ops)/sizeof(*ctx->b_ops); i++)
    th_ast_bbst_destroy(ctx->b_ops[i]);
  for(size_t i = 0; i < sizeof(ctx->u_ops)/sizeof(*ctx->u_ops); i++)
    th_ast_ubst_destroy(ctx->u_ops[i]);

  if(freectx) free(ctx);
}

// does not initialise 'internal' field.
static th_variableT* th_variable_add(
  th_variable_ctxT* const restrict ctx,
  const th_nameT id, const char* const restrict name, const size_t s_name,
  th_astT* const restrict type, const th_variable_stateT state
){
  th_variableT* const restrict var = th_variable_init(name, s_name, type, state);
  vfastrht_put(ctx->correspondences, id, var);
  return var;
}

static th_variableT* th_variable_search(th_variable_ctxT* const restrict ctx, const th_nameT id){
  return vfastrht_search_elem(ctx->correspondences, id);
}

static void th_variable_ctx_init__type(th_variable_ctxT* restrict ctx, th_tokeniser_scopeT* const restrict scope){
  th_type__var = th_variable_add(ctx, TH_TYPE__TYPE, NULL, 0, NULL, TH_VARSTATE__CONST);
  th_type__var->internal = th_variable_internal_init__canonical(th_ast_init_id(TH_TYPE__TYPE, 0, 0, scope));
  th_type__var->type = th_ast_acquire(th_type__var->internal.canonical);
}

static th_variable_ctxT* th_variable_ctx_init(th_variable_ctxT* restrict ctx, th_tokeniser_scopeT* const restrict scope){
  if(!ctx) ctx = malloc(sizeof(*ctx));

  ctx->correspondences = vfastrht_table_init();
  ctx->id_name = TH_TYPE__START;
// order is important; ctx_init__type MUST be ahead of any other init function.
  th_variable_ctx_init__type(ctx, scope);
  memset(ctx->b_ops, 0, sizeof ctx->b_ops);
  memset(ctx->u_ops, 0, sizeof ctx->u_ops);

  return ctx;
}

#endif
