#ifndef TH_TOKENISER_OPS_LET_H_INCLUDED
#define TH_TOKENISER_OPS_LET_H_INCLUDED

// handles 'let' statement in th.

#include "names.h"                                    // th_tokeniser_op__name.
#include "_includes.h"

// TODO: greatly rework this function, or at least reason about its correctness.
static const char* th_tokeniser_op__let(
  th_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(
    th_tokeniser_scope_ops_sizeof(&tokeniser->scope) != 0 ||
    th_tokeniser_scope_values_sizeof(&tokeniser->scope)
  ){
    th_error_report(TH_ERROR__LET_WRONG, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return code + strcspn(code, ";");
  }
// let is handled as a state machine.
// transition rules are:
//  name : NAME -> COLON.
//  ':'  : COLON -> TYPE.
//  '='  : COLON, TYPE -> EXPR.
//  ','  : TYPE, EXPR -> NAME.
//  ','  : NAME, COLON -> ERROR.
//  ';'  : TYPE, EXPR -> QUIT.
  enum{
    NAME,
    COLON,
    TYPE,
    EXPR
  } state = NAME;

  th_astT* const restrict node = th_ast_init(TH_TOK__LET, tokeniser->line, tokeniser->offset, TH_AST__DECLARATION);

  while(1){
    size_t len;
    const th_tokT tok = th_tok(code, &len);

    if(tok == TH_TOK__COMMA){
      if(state == NAME || state == COLON)
        th_error_report(TH_ERROR__EXPECTED_EXPRESSION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      if(state == EXPR){
        th_astT* const expr = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), tokeniser->line, tokeniser->offset);
        node->data._declaration.expr = vfastarr_append(node->data._declaration.expr, &expr, sizeof expr);
      }
      state = NAME;
    }
    else if(tok == TH_TOK__SEMICOLON){
      if(state != TYPE && state != EXPR)
        th_error_report(TH_ERROR__EXPECTED_EXPRESSION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      else if(state == TYPE){
        th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
        th_astT* const toappend = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), 0, 0);
        node->data._declaration.types = vfastarr_append(node->data._declaration.types, &toappend, sizeof toappend);
      }
      else if(state == EXPR){
        th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
        th_astT* const toappend = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), 0, 0);
        node->data._declaration.expr = vfastarr_append(node->data._declaration.expr, &toappend, sizeof toappend);
      }
      break;
    }
    else if(
      tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == TH_TOK__WHITESPACE ||
      tok == TH_TOK__NEWLINE ||
      state == EXPR
    ){
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    else if(tok == TH_TOK__ASSIGNMENT){
      if(state != COLON && state != TYPE)
        th_error_report(TH_ERROR__LET_UNEXPECTED_EQ, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      else if(state == TYPE){
        th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
        th_astT* const toappend = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), 0, 0);
        node->data._declaration.types = vfastarr_append(node->data._declaration.types, &toappend, sizeof toappend);
      }
      else              // type inference.
        node->data._declaration.types = vfastarr_append_nul(node->data._declaration.types, sizeof *node->data._declaration.types);
      state = EXPR;
    }
    else if(state == NAME){
      if(tok == TH_TOK__NAME){
        state = COLON;
        th_variableT* var = th_name_add__var(&tokeniser->scope, tokeniser->variables, code, len, TH_VARSTATE__NONE);
        node->data._declaration.vars = vfastarr_append(node->data._declaration.vars, &var, sizeof var);
      }
      else
        th_error_report(TH_ERROR__LET_EXPECTED_TYPE, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    }
    else if(state == COLON){
      if(tok == TH_TOK__EQ)         // type inferred from function.
        state = EXPR;
      else{
        if(tok != TH_TOK__COLON && tok != TH_TOK__SUBTYPE)
          th_error_report(TH_ERROR__LET_EXPECTED_TYPE, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
        state = TYPE;
      }
    }
    else if(state == TYPE){
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    code += len;
  }

  th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)node);
  return code;
}


#endif
