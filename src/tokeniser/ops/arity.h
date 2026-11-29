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
    th_astT* node = th_ast_init(TH_TOK__NAME, tokeniser->line, tokeniser->offset, TH_AST__ID);
    th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)node);
    th_error_report(TH_ERROR__AST_TOO_FEW_OPERANDS, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return NULL;
  }

  if(id_src & 1){
    th_astT* const restrict src = th_ast_init(TH_TOK__NAME, tokeniser->line, tokeniser->offset, TH_AST__ID);
    src->data.id = id_src;
    return src;
  }
  return (th_astT*)id_src;
}

// generates AST node holding 'tok' as a unary operation.
static void th_tokeniser_op__unary(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT* const restrict src = th_tokeniser_op__get_node(tokeniser, path, err);
  if(!src) return;
  th_astT* node = th_ast_init(tok, tokeniser->line, tokeniser->offset, TH_AST__UNARY);
  node->data._unary.src = src;
  th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)node);
}

// generates AST node holding 'tok' as a binary operation.
static void th_tokeniser_op__binary(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  th_astT *const restrict src0 = th_tokeniser_op__get_node(tokeniser, path, err),
           *const restrict src1 = th_tokeniser_op__get_node(tokeniser, path, err);
  if(!src0 || !src1) return;

// we add to src->up always and we modify the upper node appropriately.
  th_astT* node = th_ast_init(tok, tokeniser->line, tokeniser->offset, TH_AST__BINARY);
  node->data._binary.s0 = src0;
  node->data._binary.s1 = src1;
  th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)node);
}


#endif
