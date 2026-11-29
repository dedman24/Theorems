#ifndef TH_TOKENISER_OPS_IF_H_INCLUDED
#define TH_TOKENISER_OPS_IF_H_INCLUDED

// handles if, ternary-if operators & statements.

#include "_includes.h"

// invoked possibly due to an invalid construction of an if or of a ternary if statemet.
static void th_tokeniser_op__if_error(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_error_report(
    tok == TH_TOK__IF? TH_ERROR__IF_WRONG: TH_ERROR__IF_TERNARY_WRONG,
    TH_ERROR__COMPILER,
    path, tokeniser->line, tokeniser->offset, err
  );
}

// handles if in its operator form & ternary ifs. 
static void th_tokeniser_op__if(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_tokT required_prev = tok == TH_TOK__ELSE? TH_TOK__IF: TH_TOK__QUESTION;
  const th_tokT top = th_tokeniser_scope_ops_pull(&tokeniser->scope);
  if(top == TH_TOK__NONE || top != required_prev){
    const th_error_typeT err_type = tok == TH_TOK__ELSE? TH_ERROR__IF_ELSE_NO_PREV: TH_ERROR__IF_TERNARY_ELSE_NO_PREV;
    th_error_report(err_type, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return;
  }
// TH_TOK__IF, TH_TOK__QUESTION behave the exact same in operations. we use TH_TOK__IF for both in the AST node.
  th_astT* const restrict node = th_ast_init(TH_TOK__IF, tokeniser->line, tokeniser->offset, TH_AST__IF);
  th_nameT id_failure, id_success, id_condition;
  if(
    !(id_failure = th_tokeniser_scope_values_pull(&tokeniser->scope)) ||
    !(id_success = th_tokeniser_scope_values_pull(&tokeniser->scope)) ||
    !(id_condition = th_tokeniser_scope_values_pull(&tokeniser->scope))
  ){
    th_error_report(TH_ERROR__EXPECTED_EXPRESSION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return;
  }

  node->data._if.failure   = th_ast_make_id(id_failure,   tokeniser->line, tokeniser->offset);
  node->data._if.success   = th_ast_make_id(id_success,   tokeniser->line, tokeniser->offset);
  node->data._if.condition = th_ast_make_id(id_condition, tokeniser->line, tokeniser->offset);

  th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)node);
}

// tokenises if statement/code correctly.
static const char* th_tokenise__if(
  th_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  {                 // reaches first opened round bracket, processes it.
    th_tokT tok;
    do{
      size_t len;
      tok = th_tok(code, &len);
      if(
        tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
        tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
        tok == TH_TOK__OPENED_ROUND_BRACKET ||
        tok == TH_TOK__WHITESPACE ||
        tok == TH_TOK__NEWLINE
      )
        code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      else{
        th_error_report(TH_ERROR__IF_NO_ROUND_BRACKET, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
        return code + len;
      }
    } while(tok != TH_TOK__OPENED_ROUND_BRACKET);
  }
  {               // processes expression inside round bracket.
    signed depth = 1;
    do{
      size_t len;
      const th_tokT tok = th_tok(code, &len);
      if(tok == TH_TOK__OPENED_ROUND_BRACKET) depth++; else
      if(tok == TH_TOK__CLOSED_ROUND_BRACKET) depth--;
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
    } while(depth);
  }
  th_tokeniser_scope_ops_push(&tokeniser->scope, TH_TOK__IF);
  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__PREV_WAS_NAME, TH_TOKENISER__UNARY_ALLOWED);

  return code;
}

#endif
