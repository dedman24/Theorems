#ifndef TH_TOKENISER_OPS_ENUM_H_INCLUDED
#define TH_TOKENISER_OPS_ENUM_H_INCLUDED

#include "_includes.h"
#include <stdatomic.h>

// handles the `enum` keyword.
// format:
//  let x = enum ( 
//    A,            // normal inhabitant.
//    B : x -> x    // function-like inhabitant.
//  );
// elements of `x` are of the form `A`, `B A`, `B(B A)` and so on.
// this is just like the inductive definition of the naturals.
// `enum()` is the uninhabited type and `enum(unit)` is the `Unit` type.
// two types are equal when they have the same inhabitants.

static const char* th_tokeniser_op__enum(
  th_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  size_t len;
  for(th_tokT tok = TH_TOK__NONE; tok != TH_TOK__OPENED_ROUND_BRACKET; tok = th_tok(code, &len)){
    if(
      tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == TH_TOK__WHITESPACE ||
      tok == TH_TOK__NEWLINE
    )
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
    else
      th_error_report(TH_ERROR__EXPECTED_EXPRESSION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
  }

  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__PREV_WAS_NAME, TH_TOKENISER__UNARY_ALLOWED);
  code = th_tokeniser_dispatch(code, TH_TOK__OPENED_ROUND_BRACKET, len, tokeniser, path, err);

  unsigned depth = 1;
  while(depth){
    const th_tokT tok = th_tok(code, &len);
    code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
    if(tok == TH_TOK__OPENED_ROUND_BRACKET)
      depth++;
    else if(tok == TH_TOK__CLOSED_ROUND_BRACKET)
      depth--;    
  }
// pushes node of enum declaration.
  th_tokeniser_scope_values_push(
    &tokeniser->scope,
    (th_nameT)th_ast_init_unary(
      th_ast_make_id(th_tokeniser_scope_values_pull(&tokeniser->scope), tokeniser->line, tokeniser->offset, &tokeniser->scope),
      TH_TOK__ENUM,
      tokeniser->line,
      tokeniser->offset,
      &tokeniser->scope
    )
  );
  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);

  return code;
}

#endif
