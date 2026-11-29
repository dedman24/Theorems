#ifndef TH_INTERPRETER_OPS_TYPECHECK_H_INCLUDED
#define TH_INTERPRETER_OPS_TYPECHECK_H_INCLUDED

#include "../ctx.h"                 // th_astT.
#include "../../common/_common.h"   // variableT, errors.

// this file concerns all that type-checking must consider in th.

// a top-level qualifier is...
// I have an idea, IDK how to describe it.
// basically all above *, [] & similar.

// returns first qualif that is in top lvl, 0 otherwise.
static th_nameT th_typecheck_top_lvl(
  th_variableT* const restrict var, const th_nameT qualif,
  rcT* const restrict path, const th_fposT line, const th_fposT offset, th_error_ctxT* const restrict err
){
  th_astT* node = var->internal.type->tree;

  while(1){
    switch(node->type){
      case TH_AST__ID:
        return 0;
      case TH_AST__FUNCALL:
        th_astT* const node_qualif = node->data._funcall.fun;
        if(node_qualif->type != TH_AST__ID)
          th_error_report__u32(TH_ERROR__IMPOSSIBILITY, TH_ERROR__COMPILER, path, line, offset, err, TH_IMPOSSIBILITY__TYPECHECK_TOP_LVL);
        if(node_qualif->data.id == qualif)
          return qualif;
        node = node->data._funcall.args[0];
        break;
      default:
        if(node_qualif->type != TH_AST__ID)
          th_error_report__u32(TH_ERROR__IMPOSSIBILITY, TH_ERROR__COMPILER, path, line, offset, err, TH_IMPOSSIBILITY__TYPECHECK_TOP_LVL2);
        break;
    }
  }
}

// returns first qualif that is in top lvl, 0 otherwise.
static th_nameT th_typecheck_top_lvl__many(
  th_variableT* const restrict var, const th_nameT qualif[], const size_t c_qualif,
  rcT* const restrict path, const th_fposT line, const th_fposT offset, th_error_ctxT* const restrict err
){
  th_astT* node = var->internal.type->tree;

  while(1){
    switch(node->type){
      case TH_AST__ID:
        return 0;
      case TH_AST__FUNCALL:
        th_astT* const node_qualif = node->data._funcall.fun;
        if(node_qualif->type != TH_AST__ID)
          th_error_report__u32(TH_ERROR__IMPOSSIBILITY, TH_ERROR__COMPILER, path, line, offset, err, TH_IMPOSSIBILITY__TYPECHECK_TOP_LVL);
        for(size_t i = 0; i < c_qualif; i++){
          if(node_qualif->data.id == qualif[i])
            return qualif[i];
        }
        node = node->data._funcall.args[0];
        break;
      default:
        if(node_qualif->type != TH_AST__ID)
          th_error_report__u32(TH_ERROR__IMPOSSIBILITY, TH_ERROR__COMPILER, path, line, offset, err, TH_IMPOSSIBILITY__TYPECHECK_TOP_LVL2);
        break;
    }
  }
}

struct th_typecheck_top_lvl_getS{
  th_astT* ast;                    // abstract syntax tree underlying `dispatch`.
  th_nameT dispatch;               // type to dispatch compatibility on.
};

// gets top-level type of type `type`.
static struct th_typecheck_top_lvl_getS th_typecheck_top_lvl_get(th_astT* ast_type){
  while(1){
    switch(ast_type->type){
      case TH_AST__ID:
        return (struct th_typecheck_top_lvl_getS){ .ast = ast_type, .dispatch = ast_type->data.id };
      case TH_AST__FUNCALL:
        th_astT* fun = ast_type->data._funcall.fun;
        switch(fun->data.id){
           case TH_QUALIFIER__PTR:
           case TH_QUALIFIER__REF:
            return (struct th_typecheck_top_lvl_getS){ .ast = ast_type->data._funcall.args[0], .dispatch = fun->data.id };
          default: break;
        }
        ast_type = ast_type->data._funcall.args[0];
        break;
      default:
        *(volatile char*)NULL = 67;
        break;
    }
  }
}

static bool th_typecheck_top_lvl_is(const th_nameT type, const th_variableT* const var_type){
  th_astT* ast_type = var_type->internal.type->tree;

  while(1){
    switch(ast_type->type){
      case TH_AST__ID:
        return ast_type->data.id == type;
      case TH_AST__FUNCALL:
        th_astT* fun = ast_type->data._funcall.fun;
        switch(fun->data.id){
           case TH_QUALIFIER__PTR:
           case TH_QUALIFIER__REF:
            return fun->data.id == type;
          default: break;
        }
        ast_type = ast_type->data._funcall.args[0];
        break;
      default:
        *(volatile char*)NULL = 67;
        break;
    }
  }
}

static bool th_typecheck_compatible__ptr(
  const th_nameT dispatch0, th_astT* const ast0, const th_nameT dispatch1, th_astT* const ast1, const th_tokT op
){
  switch(op){
    case TH_TOK__PLUS:
      return th_type__isint(dispatch1);
    case TH_TOK__ASSIGNMENT:
    // NULL support.
      if(dispatch0 == TH_TYPE__NULLPTR)
        return true;
      if(dispatch1 != dispatch0)
        return false;
      const struct th_typecheck_top_lvl_getS top0 = th_typecheck_top_lvl_get(ast0), top1 =  th_typecheck_top_lvl_get(ast1);
      return top0.dispatch == top1.dispatch;
    default:
      return false;
  }
}

// op ~ operation under which typechecking is being performed.
//   important because, for example, `+` is compatible only on ptr-integer, but assignment is compatible only on ptr-ptr.
//   certain ops are never valid on pointers.
static bool th_typecheck_compatible(
  const th_variableT* const types[], const size_t c_types, const th_tokT op,
  th_nameT* const restrict dispatch, th_variable_ctxT* const restrict variables
){
  if(c_types == 0) return false;              // 0 types is invalid, possibly an error.
  if(!types[0] || !th_typecheck_top_lvl_is(TH_TYPE__TYPE, types[0]->type)) return false;
  const struct th_typecheck_top_lvl_getS t0_top = th_typecheck_top_lvl_get(types[0]->internal.type->tree);

  if(dispatch)
    *dispatch = t0_top.dispatch;

  for(size_t i = 1; i < c_types; i++){
    if(!types[i] || !th_typecheck_top_lvl_is(TH_TYPE__TYPE, types[i]->type)) return false;

    const struct th_typecheck_top_lvl_getS top = th_typecheck_top_lvl_get(types[i]->internal.type->tree);
    switch(top.dispatch){
      case TH_TYPE__NULLPTR:
      case TH_QUALIFIER__PTR:
      case TH_QUALIFIER__REF:
        return th_typecheck_compatible__ptr(t0_top.dispatch, t0_top.ast, top.dispatch, top.ast, op);
      default:                            // all other types compare by value.
        if(top.dispatch != t0_top.dispatch) return false;
    }
  }

  return true;
}

// two types are equal when their contents are.
static bool th_typecheck_equal(const th_variableT* const t0, const th_variableT* const t1){
// simple optimisation by checking that pointers are equal.
// if they are, they _must_ be pointing to the same thing.
  if(t0 == t1) return true;
  if(t0->internal.type == t1->internal.type) return true;
  return th_ast_equal(t0->internal.type->tree, t1->internal.type->tree);
}

// TODO: formalise what these options should be.

// performs th typeis operation.
static th_variableT* th_op__typeis(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }
  th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err),
                *const v1 = th_interpret(node->data._binary.s1, variables, path, err);
  if(!v0 || !v1){
    if(v0 && v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1 && v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }

  if(!th_typecheck_top_lvl_is(TH_TYPE__TYPE, v0->type))
    th_error_report(TH_ERROR__TYPEIS_SECOND_ARG, TH_ERROR__COMPILER, path, node->line, node->offset, err);
  else if(v0 != v1->type)
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0, v1->type);

  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return NULL;
}

// performs th typeisnt operation.
static th_variableT* th_op__typeisnt(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }
  th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err),
                *const v1 = th_interpret(node->data._binary.s1, variables, path, err);
  if(!v0 || !v1){
    if(v0 && v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1 && v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }

  if(!th_typecheck_top_lvl_is(TH_TYPE__TYPE, v0->type))
    th_error_report(TH_ERROR__TYPEIS_SECOND_ARG, TH_ERROR__COMPILER, path, node->line, node->offset, err);
  else if(v0 == v1->type)
    th_error_report__type_2(TH_ERROR__TYPE_INCOMPATIBLE_OP, TH_ERROR__COMPILER, path, node->line, node->offset, err, variables, v0, v1->type);

  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return NULL;
}

// performs th istype operation.
static th_variableT* th_op__istype(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err){
  if(node->type != TH_AST__BINARY){
    th_error_report__u32_2(TH_ERROR__INTERPRETER_AST_TYPE, TH_ERROR__COMPILER, path, node->line, node->offset, err, node->type, TH_AST__BINARY);
    return NULL;
  }
  th_variableT *const v0 = th_interpret(node->data._binary.s0, variables, path, err),
                *const v1 = th_interpret(node->data._binary.s1, variables, path, err);
  if(!v0 || !v1){
    if(v0 && v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
    if(v1 && v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);
    return NULL;
  }

  if(!th_typecheck_top_lvl_is(TH_TYPE__TYPE, v0->type))
    th_error_report(TH_ERROR__TYPEIS_SECOND_ARG, TH_ERROR__COMPILER, path, node->line, node->offset, err);
  th_variableT* const restrict result = v0 == v1->type? th_variable__true: th_variable__false;

  if(v0->state & TH_VARSTATE__FREEALL) th_variable_destroy(v0);
  if(v1->state & TH_VARSTATE__FREEALL) th_variable_destroy(v1);

  return result;
}

#endif
