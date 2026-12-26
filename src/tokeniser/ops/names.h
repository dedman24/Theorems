#ifndef TH_TOKENISER_OPS_NAMES_H_INCLUDED
#define TH_TOKENISER_OPS_NAMES_H_INCLUDED

#include "_includes.h"

// stdlib includes.
#include "alloca.h"

// safely & correctly pushes nameT.
// NOTE: this is not correct! smth like f g x -> f(g)(x), and not f(g(x))!
// this could work, if it were not for how we handle types.
// also doesn't work with brackets I'm pretty sure.
// note: perhaps this has to be the main way names are added?
static void th_tokeniser_op__name_push(th_tokeniserT* const restrict tokeniser, const th_nameT name){
  if(!th_tokeniser_scope_state_test(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME)){
    th_tokeniser_scope_values_push(&tokeniser->scope, name);
    return;
  }
  const th_nameT prev = th_tokeniser_scope_values_pull(&tokeniser->scope);
  th_tokeniser_scope_values_push(
    &tokeniser->scope,
    (th_nameT)th_ast_init_binary(
      th_ast_make_id(prev, tokeniser->line, tokeniser->line, &tokeniser->scope),
      th_ast_make_id(name, tokeniser->line, tokeniser->line, &tokeniser->scope),
      TH_TOK__FUNCALL, tokeniser->line, tokeniser->offset, &tokeniser->scope
    )
  );
}

// save for declarations, always returns code + len.
static const char* th_tokeniser_op__name(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  const th_nameT name = th_name_add(&tokeniser->scope, tokeniser->variables, code, len, th_tokeniser_scope_varstate_get(&tokeniser->scope));
  th_tokeniser_op__name_push(tokeniser, name);
  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);
  return code + len;
}

static void th_tokeniser_op__value(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);
  const th_nameT value = th_value_add(code, len, tokeniser, err, path, tokeniser->line, tokeniser->offset);
  th_tokeniser_scope_values_push(&tokeniser->scope, value);
}

static void th_tokeniser_op__char(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);
  const th_nameT character = th_char_add(code, len, tokeniser, err, path, tokeniser->line, tokeniser->offset);
  th_tokeniser_scope_values_push(&tokeniser->scope, character);
}

static void th_tokeniser_op__string(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__UNARY_ALLOWED, TH_TOKENISER__PREV_WAS_NAME);
  const th_nameT string = th_string_add(code, len, tokeniser, err, path, tokeniser->line, tokeniser->offset);
  th_tokeniser_scope_values_push(&tokeniser->scope, string);
}

#endif
