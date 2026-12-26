#ifndef TH_TOKENISER_OPS_LET_H_INCLUDED
#define TH_TOKENISER_OPS_LET_H_INCLUDED

// handles 'let' statement in th.

#include "names.h"                                    // th_tokeniser_op__name.
#include "_includes.h"

// TODO: greatly rework this function, or at least reason about its correctness.
static const char* th_tokeniser_op__let(
  th_tokeniserT* const restrict tokeniser, const char* restrict code, const th_tokT tok,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  if(
    th_tokeniser_scope_ops_sizeof(&tokeniser->scope) != 0 ||
    th_tokeniser_scope_values_sizeof(&tokeniser->scope)
  ){
    th_error_report(TH_ERROR__DECL_WRONG, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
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

  th_astT *type = NULL, *expr = NULL;
  th_variableT* var = NULL; 

  th_tokeniser_scope_inc(&tokeniser->scope);
  th_tokeniser_scope_state_or(&tokeniser->scope, TH_TOKENISER__CSE|TH_TOKENISER__LET);

  while(1){
    size_t len;
    const th_tokT tok = th_tok(code, &len);

    if(tok == TH_TOK__COMMA){
      if(state == NAME || state == COLON)
        th_error_report(TH_ERROR__EXPECTED_EXPRESSION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      if(state == EXPR){
        expr = th_ast_make_id(
          th_tokeniser_scope_values_pull(&tokeniser->scope),
          tokeniser->line, tokeniser->offset, &tokeniser->scope
        );
      }

      th_tokeniser_scope_dec(&tokeniser->scope, tokeniser, path, err);
      th_tokeniser_scope_values_push(
        &tokeniser->scope,
        (th_nameT)th_ast_init_declaration(type, expr, var, tok, tokeniser->line, tokeniser->offset, &tokeniser->scope)
      );
      if(type)
        var->type = th_ast_acquire(type);
      expr = NULL; type = NULL; var = NULL;
      th_tokeniser_scope_inc(&tokeniser->scope);
      th_tokeniser_scope_state_or(&tokeniser->scope, TH_TOKENISER__CSE);
      state = NAME;
    }
    else if(tok == TH_TOK__SEMICOLON){
      if(state != TYPE && state != EXPR)
        th_error_report(TH_ERROR__EXPECTED_EXPRESSION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      else if(state == TYPE){
        th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
        type = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), tokeniser->line, tokeniser->offset, &tokeniser->scope);
      }
      else if(state == EXPR){
        th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
        expr = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), tokeniser->line, tokeniser->offset, &tokeniser->scope);
      }
      th_tokeniser_scope_dec(&tokeniser->scope, tokeniser, path, err);
      th_tokeniser_scope_values_push(
        &tokeniser->scope,
        (th_nameT)th_ast_init_declaration(type, expr, var, tok, tokeniser->line, tokeniser->offset, &tokeniser->scope)
      );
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
      th_tokeniser_scope_state_and(&tokeniser->scope, ~TH_TOKENISER__LET);    // can't be extended too much.
      if(state != COLON && state != TYPE)
        th_error_report(TH_ERROR__DECL_UNEXPECTED_EQ, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      else if(state == TYPE){
        th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
        type = th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), tokeniser->line, tokeniser->offset, &tokeniser->scope);
      }
      else              // type inference during tc.
        type = NULL;
      state = EXPR;
    }
    else if(state == NAME){
      if(tok == TH_TOK__COLON) state = COLON;
      else if(tok != TH_TOK__NAME)
        th_error_report(TH_ERROR__DECL_EXPECTED_TYPE, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      else if(var)
        th_error_report(TH_ERROR__UNEXPECTED_IDENTIFIER, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      else
        var = th_name_add__var(&tokeniser->scope, tokeniser->variables, code, len, tok == TH_TOK__CONST? TH_VARSTATE__CONST: TH_VARSTATE__NONE);
    }
    else if(state == COLON){
      th_tokeniser_scope_state_or(&tokeniser->scope, TH_TOKENISER__LET);
      state = tok == TH_TOK__EQ? EXPR: TYPE;
    }
// without `else` because state == COLON -> state == TYPE transition is valid.
    if(state == TYPE){
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    code += len;
  }

  return code;
}


#endif
