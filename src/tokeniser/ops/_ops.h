#ifndef TH_TOKENISER_OPS_INCLUDED
#define TH_TOKENISER_OPS_INCLUDED

#include "_includes.h"

#include "if.h"
#include "let.h"
#include "misc.h"
#include "arity.h"
#include "names.h"
#include "types.h"
#include "qualifs.h"

// generates AST node holding 'tok'.
static void th_tokeniser_dispatch__ast(
  const th_tokT tok, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// this scheme isn't great, because unary operators like '--', '++' can be followed by binary operators; certain operators are _unary by themselves_.
  if(tok == TH_TOK__IF || tok == TH_TOK__QUESTION)
    th_tokeniser_op__if_error(tok, tokeniser, path, err);
  else if(tok == TH_TOK__COLON || tok == TH_TOK__ELSE)
    th_tokeniser_op__if(tok, tokeniser, path, err);
  else if(tok == TH_TOK__FOR);
  else if(tok == TH_TOK__DEFER);
  else if(tok == TH_TOK__DO);
  else if(tok == TH_TOK__WHILE);
  else if(tok == TH_TOK__MATCH);
  else if(tok > TH_TOK__UNARY_START && tok < TH_TOK__UNARY_END)
    th_tokeniser_op__unary(tok, tokeniser, path, err);
  else
    th_tokeniser_op__binary(tok, tokeniser, path, err);
}

static const char* th_tokeniser_dispatch(
  const char* restrict code, th_tokT tok, const size_t len, th_tokeniserT* const restrict tokeniser, 
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// special cases to be handled on their own.
  switch(tok){
    case TH_TOK__OPENED_SINGLE_LINE_COMMENT: return th_tokeniser_op__comment_single(tokeniser, code, len, path, err);
    case TH_TOK__OPENED_MULTI_LINE_COMMENT: return th_tokeniser_op__comment_multi(tokeniser, code, len, path, err);
    case TH_TOK__OPENED_CURLY_BRACKET: return th_tokeniser_op__opened_curly_bracket(tokeniser, code, len, path, err);
    case TH_TOK__CLOSED_CURLY_BRACKET: return th_tokeniser_op__closed_curly_bracket(tokeniser, code, len, path, err);
    case TH_TOK__OPENED_ROUND_BRACKET: return th_tokeniser_op__opened_round_bracket(tokeniser, code, len, path, err);
    case TH_TOK__CLOSED_ROUND_BRACKET: return th_tokeniser_op__closed_round_bracket(tokeniser, code, len, path, err);
    case TH_TOK__WHITESPACE: return th_tokeniser_op__whitespace(tokeniser, code, len, path, err);
    case TH_TOK__NEWLINE: return th_tokeniser_op__newline(tokeniser, code, len, path, err);
    case TH_TOK__STRING: th_tokeniser_op__string(tokeniser, code, len, path, err); break;
    case TH_TOK__VALUE: th_tokeniser_op__value(tokeniser, code, len, path, err); break;
    case TH_TOK__CHAR: th_tokeniser_op__char(tokeniser, code, len, path, err); break;
    case TH_TOK__NAME: return th_tokeniser_op__name(tokeniser, code, len, path, err);
    case TH_TOK__LET: return th_tokeniser_op__let(tokeniser, code + len, path, err);
    case TH_TOK__IF: return th_tokenise__if(tokeniser, code + len, path, err);
    case TH_TOK__NONE:
      th_error_report(TH_ERROR__TOKENISER_UNKNOWN_TOKEN, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
      return code + len;
    default:
      if(th_tokeniser_scope_state_test(&tokeniser->scope, TH_TOKENISER__UNARY_ALLOWED) && tok != TH_TOK__SEMICOLON){
        tok = th_tokeniser_unary_tok(tok);
        if(tok == TH_TOK__NONE){
          th_error_report(TH_ERROR__TOKENISER_INVALID_UNARY, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
          return code + len;
        }
      }
      if(th_tokeniser__operand_qualifs(tok, tokeniser, path, err)) break;
      th_tokT top = th_tokeniser_scope_ops_top(&tokeniser->scope);
      if(top != TH_TOK__NONE){
        if(th_priority[top] <= th_priority[tok])
          goto SKIP_PRIO;
        do{
          th_tokeniser_scope_ops_remove(&tokeniser->scope, 1);
          th_tokeniser_dispatch__ast(top, tokeniser, path, err);
          if((top = th_tokeniser_scope_ops_top(&tokeniser->scope)) == TH_TOK__NONE)
            break;
        } while(th_priority[top] > th_priority[tok]);
      }
    SKIP_PRIO:
      th_tokeniser_scope_state_andor(&tokeniser->scope, ~TH_TOKENISER__PREV_WAS_NAME, TH_TOKENISER__UNARY_ALLOWED);
      
      if(tok == TH_TOK__SEMICOLON) 
          th_tokeniser_op__semicolon(tokeniser);
      else if(tok != TH_TOK__DECLARATION)
        th_tokeniser_scope_ops_push(&tokeniser->scope, tok);
      break;
  }
  return code + len;
}

#endif
