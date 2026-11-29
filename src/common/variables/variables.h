#ifndef TH_COMMON_VARIABLES_H_INCLUDED
#define TH_COMMON_VARIABLES_H_INCLUDED

// handles variables, variable ctx.

#include "ctx.h"                            // important data types.
#include "types.h"                          // type handling.
#include "basics.h"                         // basic operations.
#include "../tok.h"                         // th__representation_tokT.
#include "../linking/rc.h"                  // reference-counted strings.
#include "../linking/vfastarr.h"            // vfastarr functions.

#include "../../interpreter/ast.h"          // abstract syntax tree, for type handling. allows arbitrarily complex propositions as types.

// stdlib includes.
#include "stddef.h"         // size_t, NULL.
#include "stdlib.h"         // malloc, free.

// some day you'll realise that everything here sux.
// some day we'll all be fine, consumed by the dust...

static th_variable_stateT th_varstate_op2(const th_variable_stateT q0, const th_variable_stateT q1){
  return q0 & q1;
}

// tries to combine C types.
// very ugly, but nothing else can be done.
static th_nameT th_type__combine(const th_nameT t0, const th_nameT t1){
  switch(t0){
    case TH_TYPE__SHORT: 
      return t1 == TH_TYPE__INT? 
        TH_TYPE__SHORT:
        TH_TYPE__NONE;
    case TH_TYPE__LONG:
      switch(t1){
        case TH_TYPE__INT:    return TH_TYPE__LONG;           // long int == long.
        case TH_TYPE__LONG:   return TH_TYPE__LONG_LONG;      // long long != long.
        case TH_TYPE__DOUBLE: return TH_TYPE__LONG_DOUBLE;    // long double != long.
        default: return TH_TYPE__NONE;
      }
    case TH_TYPE__ULONG:
      switch(t1){
        case TH_TYPE__INT:    return TH_TYPE__ULONG;          // unsigned long int == unsigned long.
        case TH_TYPE__LONG:   return TH_TYPE__ULONG_LONG;     // unsigned long long != unsigned long.
        default: return TH_TYPE__NONE;
      }
    case TH_TYPE__LONG_LONG:
      return t1 == TH_TYPE__INT?
        TH_TYPE__LONG_LONG:
        TH_TYPE__NONE;
    case TH_TYPE__SIGNED:
      switch(t1){
        case TH_TYPE__U8:  return TH_TYPE__I8;
        case TH_TYPE__U16: return TH_TYPE__I16;
        case TH_TYPE__U32: return TH_TYPE__I32;
        case TH_TYPE__U64: return TH_TYPE__I64;
        case TH_TYPE__CHAR: return TH_TYPE__SCHAR;
        case TH_TYPE__SIZE: return TH_TYPE__SSIZE;

        case TH_TYPE__SHORT:
        case TH_TYPE__INT: 
        case TH_TYPE__LONG:
        case TH_TYPE__LONG_LONG:
          return t1;

        default:
          return TH_TYPE__NONE;
      }
    case TH_TYPE__UNSIGNED:
      switch(t1){
        case TH_TYPE__I8:  return TH_TYPE__U8;
        case TH_TYPE__I16: return TH_TYPE__U16;
        case TH_TYPE__I32: return TH_TYPE__U32;
        case TH_TYPE__I64: return TH_TYPE__U64;
        case TH_TYPE__CHAR: return TH_TYPE__UCHAR;

        case TH_TYPE__SHORT:
        case TH_TYPE__INT: 
        case TH_TYPE__LONG:
        case TH_TYPE__LONG_LONG:
        case TH_TYPE__SSIZE:
          return t1 + 2;          // for these types, 'type + 2' returns the unsigned equivalent. quite unsafe but very fast.

        default:
          return TH_TYPE__NONE;
      }
    default: return TH_TYPE__NONE;
  }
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
  for(th_nameT i = TH_QUALIFIER_MIN; i < TH_QUALIFIER_MAX; i += 2)
    th_variable_add(ctx, i, NULL, 0, th_typevar(TH_TYPE__QUALIFIER), TH_VARSTATE__FREENAME);
  return ctx;
}

// returns NULL-terminated string holding qualifier name.
// has to be destroyed with vfastarr.
static char* th_qualif_str_construct(void* qualif_name, const th_variableT* const restrict qualif, const th_nameT id_qualif, th_variable_ctxT* const restrict variables, size_t* const restrict s_qualif_name){
  if((qualif->state & TH_VARSTATE__COMPOUNDQ) == 0){
    if(!id_qualif) return NULL;
    if(qualif_name) 
      return vfastarr_append_str(qualif_name, th_qualifier__strings[id_qualif]);
    else
      return vfastarr_clone_str(th_qualifier__strings[id_qualif]);
  }
  const bool null_terminate = qualif_name == NULL;
  if(!qualif_name)
    qualif_name = vfastarr_init(sizeof(char));
  th_astT* node = qualif->internal.qualif;

  while(1){
    switch(node->type){
      case TH_AST__ID:
        if(node->data.id < TH_TYPE_MAX)
          qualif_name = vfastarr_append_str(qualif_name, th_qualifier__strings[node->data.id]);
        else{                       // variable is defined from other variable, so we have to use that name.
          th_variableT* const restrict v = th_variable_search(variables, node->data.id);
          qualif_name = vfastarr_append(qualif_name, v->name, v->s_name);
        }
        if(null_terminate){
          *s_qualif_name = vfastarr_size(qualif_name);
          qualif_name = vfastarr_append_char(qualif_name, '\0');
        }
        return qualif_name;
      case TH_AST__FUNCALL:
        th_astT* const restrict fun = node->data._funcall.fun;
      // NOTE: supports unary qualifiers like *, immut, const but not binary ones like arrays (or even function types TwT).
      // upgrade code for when the type comes to add those.
        qualif_name = vfastarr_append_str(qualif_name, th_qualifier__strings[fun->data.id]);
        if(!node->data._funcall.args[0]){
          if(null_terminate){
            *s_qualif_name = vfastarr_size(qualif_name);
            qualif_name = vfastarr_append_char(qualif_name, '\0');
          }
          return qualif_name;
        }
        else
          qualif_name = vfastarr_append_char(qualif_name, ' ');
        node = node->data._funcall.args[0];
        break;
      default:      // should be impossible to arrive here, but I CBA to report an error, so we force a segfault :PPP.
        *(volatile uint8_t*)NULL = 67;
        break;
    }
  }
}

// returns NULL-terminated string holding fully qualified type name.
// has to be destroyed with vfastarr.
static char* th_type_str_construct(const th_astT* type, th_variable_ctxT* const restrict variables, size_t* s_type_name){
  char* type_name = vfastarr_init(sizeof(char));

  while(1){
    switch(type->type){
      case TH_AST__ID:
        if(type->data.id < TH_TYPE_MAX)
          type_name = vfastarr_append_str(type_name, th_type__strings[type->data.id]);
        else{                       // variable is defined from other variable, so we have to use that name.
          th_variableT* const restrict v = th_variable_search(variables, type->data.id);
          type_name = vfastarr_append(type_name, v->name, v->s_name);
        }
        *s_type_name = vfastarr_size(type_name);
        type_name = vfastarr_append_char(type_name, '\0');
        return type_name;
      case TH_AST__FUNCALL:
        th_astT* const restrict fun = type->data._funcall.fun;
      // NOTE: supports unary qualifiers like *, immut, const but not binary ones like arrays (or even function types TwT).
      // upgrade code for when the type comes to add those.
        th_variableT* const restrict var_qualif = th_variable_search(variables, fun->data.id);
        type_name = th_qualif_str_construct(type_name, var_qualif, fun->data.id, variables, NULL);
        type_name = vfastarr_append_char(type_name, ' ');
        type = type->data._funcall.args[0];
        break;
      default:      // should be impossible to arrive here, but I CBA to report an error, so we force a segfault :PPP.
        *(volatile uint8_t*)NULL = 67;
        break;
    }
  }
}

#endif
