#ifndef TH_TOKENISER_OPS_BINARY_H_INCLUDED
#define TH_TOKENISER_OPS_BINARY_H_INCLUDED

#include "_includes.h"

// sees if token has corresponding unary version, returns TH_TOK__NONE if none is found.
static th_tokT th_tokeniser_unary_tok(const th_tokT op){
  switch(op){
    case TH_TOK__PLUS: return TH_TOK__UNARY_PLUS;
    case TH_TOK__MINUS: return TH_TOK__UNARY_MINUS;
    case TH_TOK__STAR: return TH_TOK__UNARY_STAR;
    case TH_TOK__AMPERSAND: return TH_TOK__UNARY_AMPERSAND;
    case TH_TOK__SIZEOF: return TH_TOK__UNARY_SIZEOF;
    case TH_TOK__TYPEOF: return TH_TOK__UNARY_TYPEOF;
    case TH_TOK__COUNTOF: return TH_TOK__UNARY_COUNTOF;
// tokens that are valid by themselves as the start of a line (statements) belong here.
    case TH_TOK__OPENED_ROUND_BRACKET: return TH_TOK__OPENED_ROUND_BRACKET;
// tokens that are not valid by themselves (most operators) belong here.
    default: return TH_TOK__NONE;
  }
}

static th_astT* th_tokeniser_op__get_node(th_tokeniserT* const restrict tokeniser, rcT* const restrict path, th_error_ctxT* const restrict err){
  const th_nameT id_src = th_tokeniser_scope_values_pull(&tokeniser->scope);
  if(!id_src){            // not enough operands.
    th_tokeniser_scope_values_push(
      &tokeniser->scope,
      (th_nameT)th_ast_init_id(0, tokeniser->line, tokeniser->offset, &tokeniser->scope)       // what do we even do here?
    );
    th_error_report(TH_ERROR__AST_TOO_FEW_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return NULL;
  }

  if(id_src & 1)
    return th_ast_init_id(id_src, tokeniser->line, tokeniser->offset, &tokeniser->scope);
  return (th_astT*)id_src;
}

// generates AST node holding 'tok' as a unary operation.
static void th_tokeniser_op__unary(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* const restrict src = th_tokeniser_op__get_node(tokeniser, path, err);
  if(!src) return;
  th_tokeniser_scope_values_push(
    &tokeniser->scope,
    (th_nameT)th_ast_init_unary(src, tok, tokeniser->line, tokeniser->offset, &tokeniser->scope)
  );
}

// generates AST node holding 'tok' as a binary operation.
static void th_tokeniser_op__binary(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT *const restrict src0 = th_tokeniser_op__get_node(tokeniser, path, err),
           *const restrict src1 = th_tokeniser_op__get_node(tokeniser, path, err);
  if(!src0 || !src1) return;

  th_tokeniser_scope_values_push(
    &tokeniser->scope,
    (th_nameT)th_ast_init_binary(src0, src1, tok, tokeniser->line, tokeniser->offset, &tokeniser->scope)
  );
}


#endif
