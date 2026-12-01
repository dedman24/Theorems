#ifndef TH_COMMON_VARIABLES_H_INCLUDED
#define TH_COMMON_VARIABLES_H_INCLUDED

// handles variables, variable ctx.

#include "ctx.h"                            // important data types.
#include "types.h"                          // type handling.
#include "basics.h"                         // basic operations.
#include "../tok.h"                         // th__representation_tokT.
#include "../linking/rc.h"                  // reference-counted strings.
#include "../linking/vfastarr.h"            // vfastarr functions.

#include "../ast/ast.h"                     // abstract syntax tree, for type handling. allows arbitrarily complex propositions as types.

// stdlib includes.
#include "stddef.h"         // size_t, NULL.
#include "stdlib.h"         // malloc, free.

// some day you'll realise that everything here sux.
// some day we'll all be fine, consumed by the dust...

static th_variable_stateT th_varstate_op2(const th_variable_stateT q0, const th_variable_stateT q1){
  return q0 & q1;
}

// does not initialise 'internal' field.
static th_variableT* th_variable_init(
  const char* const restrict name, const size_t s_name,
  th_variableT* const type, const th_variable_stateT state
){
  th_variableT* const restrict var = malloc(sizeof(*var));

  var->name = name;
  var->s_name = s_name;
  var->type = type;
  var->state = state;

  return var;
}

static void th_variable_clone__internal(th_variableT* const restrict dst, th_variableT* const restrict src){
  if(dst->type == th_typevar(TH_TYPE__TYPE))
    dst->internal.type = th_type__internal_acquire(src->internal.type);
  else if(dst->type == th_typevar(TH_TYPE__STRING))
    dst->internal.string = rc_own(src->internal.string);
  else
    dst->internal = src->internal;
}

static th_variableT* th_variable_clone(
  th_variableT* const restrict src,
  const th_variable_stateT newstate
){
  th_variableT* const restrict dst = th_variable_init(src->name, src->s_name, src->type, src->state | newstate);
  th_variable_clone__internal(dst, src);

  return dst;
}

static void th_variable_destroy(th_variableT* const restrict real){
  if(real->state & TH_VARSTATE__FREENAME) free((void*)real->name);
  if(real->type == th_typevar(TH_TYPE__TYPE))
    th_type__internal_destroy(real->internal.type);
  else if(real->type == th_typevar(TH_TYPE__STRING))
    rc_disown(real->internal.string);
  free(real);
}

static void th_variable_destroy__rht(vfastrht_objT* const restrict var){
  th_variableT* const restrict real = (th_variableT*)var;
  if(real->state & TH_VARSTATE__FREENAME) free((void*)real->name);
  if(real->type == th_typevar(TH_TYPE__TYPE))
    th_type__internal_destroy(real->internal.type);
  else if(real->type == th_typevar(TH_TYPE__STRING))
    rc_disown(real->internal.string);
  free(real);
}

static th_nameT th_variable_name(th_variable_ctxT* restrict ctx){
  return ctx->id_name += 2;
}

static void th_variable_ctx_destroy(th_variable_ctxT* const restrict ctx, const bool freectx){
  vfastrht_table_destroy(ctx->correspondences, th_variable_destroy__rht);
  if(freectx) free(ctx);
}

// does not initialise 'internal' field.
static th_variableT* th_variable_add(
  th_variable_ctxT* const restrict ctx,
  const th_nameT id, const char* const restrict name, const size_t s_name,
  th_variableT* const type, const th_variable_stateT state
){
  th_variableT* const restrict var = th_variable_init(name, s_name, type, state);
  vfastrht_put(ctx->correspondences, id, var);
  return var;
}

static th_variableT* th_variable_search(th_variable_ctxT* const restrict ctx, const th_nameT id){
  return vfastrht_search_elem(ctx->correspondences, id);
}

static void th_variable_ctx_init__type(th_variable_ctxT* restrict ctx){
  th_variableT* const restrict type = th_variable_add(ctx, TH_TYPE__TYPE, NULL, 0, NULL, TH_VARSTATE__NONE);
  type->type = type;
  type->internal.type = th_type__internal_init__id(TH_TYPE__TYPE);
  th_type__var_arr[TH_TYPE__TYPE/2] = type;

  for(size_t i = TH_TYPE_MIN; i < TH_TYPE_MAX; i+=2){
    if(i == TH_TYPE__TYPE) continue;
    th_type__var_arr[i/2] = th_variable_add(ctx, i, NULL, 0, type, TH_VARSTATE__NONE);
    th_type__var_arr[i/2]->internal.type = th_type__internal_init__id(i);
  }
}

static th_variable_ctxT* th_variable_ctx_init(th_variable_ctxT* restrict ctx){
  if(!ctx) ctx = malloc(sizeof(*ctx));

  ctx->correspondences = vfastrht_table_init();
  ctx->id_name = TH_NAME__ID_START;
// order is important; ctx_init__type MUST be ahead of any other init function.
  th_variable_ctx_init__type(ctx);
  th_variable_ctx_init__basic(ctx);
  return ctx;
}

#endif
