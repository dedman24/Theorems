#ifndef TH_COMMON_AST_TYPING_H_INCLUDED
#define TH_COMMON_AST_TYPING_H_INCLUDED

#include "ast.h"                      // th_astT.
#include "../variables/variables.h"   // th_variableT.

// stdlib includes.
#include "stddef.h"                   // size_t.

static void* th_type_str_construct__r(char* restrict str, const th_astT* const restrict node, th_variable_ctxT* const restrict variables){
  switch(node->type){
    case TH_AST__ID:
      th_variableT* const restrict v = th_variable_search(variables, node->data.id);
      return vfastarr_append(str, v->name, v->s_name);
    case TH_AST__FUNCALL:
      str = th_type_str_construct__r(str, node->data._funcall.fun, variables);
      return th_type_str_construct__r(str, node->data._funcall.arg, variables);
    case TH_AST__BINARY:
      str = th_type_str_construct__r(str, node->data._binary.s0, variables);
      str = vfastarr_append_char(str, ' ');
      str = vfastarr_append_str(str, th_tok_strings[node->op]);
      str = vfastarr_append_char(str, ' ');
      return th_type_str_construct__r(str, node->data._binary.s1, variables);
    case TH_AST__UNARY:                 // NOTE: doesn't really work with prefix/postfix increment, which is fine as long as they are never present in types.
      str = vfastarr_append_str(str, th_tok_strings[node->op]);
      return th_type_str_construct__r(str, node->data._unary.src, variables);
    default:
      *(volatile uint8_t*) NULL = 67;
      return NULL;
  }
}

// returns vfastarr obj holding string representation of type.
static void* th_type_str_construct(const th_astT* const restrict ast_type, th_variable_ctxT* const restrict variables){
  char* restrict str = th_type_str_construct__r(
    vfastarr_init(sizeof *str),
    ast_type,
    variables
  );
  str = vfastarr_append_nul(str, sizeof *str);
  return str;
}

#endif
