#ifndef TH_TOKENISER_OPS_TYPES_H_INCLUDED
#define TH_TOKENISER_OPS_TYPES_H_INCLUDED

// special-case tokeniser type handler/s.
// called whenever a bracket is encountered after a type, or (TBA) inside a 'theorem' statement.
// supports:
//  - declarations.
//  - types expressed by themselves.
// only for the modest price of free.99$!
// with this, we should be done with what I consider the 'hard stuff'.

#include "qualifs.h"                      // th_tok__get_qualif_id.
#include "../tokeniser/tokeniser.h"       // tokeniser ctx & similar.

// called whenever the 'type-(' sequence is encountered.
// expects top of values to be type.
// assumes 'code' points to char after first opened round bracket.
// NOTE: currently does not support user-defined 'qualifiers-as-functions', but it'd require very little.
// I want to focus on correctness first.
static const char* th_tokeniser__type_handler(
  th_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// process entry, add to ast.
// go one step inside.
//
// top ~ top node, actual final type.
// curr ~ current node we're handling, which may or may not be top.
// data always added to `curr->data._funcall.args[0]`.
  th_astT *top = NULL, *curr = NULL;
  for(unsigned level = 1; level != 0;){         // I don't want 'level' to be in any other scope.
    size_t len;
    const th_tokT tok = th_tok(code, &len);
    if(tok == TH_TOK__OPENED_ROUND_BRACKET){ level++; code += len; continue; }
    if(tok == TH_TOK__CLOSED_ROUND_BRACKET){ level--; code += len; continue; }
    if(
      tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == TH_TOK__WHITESPACE ||
      tok == TH_TOK__NEWLINE
    ){
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    const th_nameT qualif = tok == TH_TOK__NAME? th_name_search(&tokeniser->scope, code, len): th_tok__get_qualif_id(tok);
    if(!qualif)
      th_error_report(TH_ERROR__QUALIFIER_NONE, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    if(!top){
      top = th_ast_init__weak(TH_TOK__FUNCALL, tokeniser->line, tokeniser->offset, TH_AST__FUNCALL);
      top->data._funcall.fun = th_ast_init(qualif, 0, 0, TH_AST__ID);
      top->data._funcall.args = vfastarr_init_explicit(1, 1, sizeof *top->data._funcall.args);
      curr = top;
    }
    else
      curr = th_type__ast_init_lower(curr, qualif);
    code += len;
  }
// checks if followed by function or array specifier.
  
  while(1){
    size_t len;
    const th_tokT tok = th_tok(code, &len);
    if(
      tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == TH_TOK__WHITESPACE ||
      tok == TH_TOK__NEWLINE
    ){
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    const th_nameT qualif = tok == TH_TOK__NAME? th_name_search(&tokeniser->scope, code, len): th_tok__get_qualif_id(tok);
    if(!qualif) break;

    curr = th_type__ast_init_lower(curr, qualif);
    code += len;
    break;
  }
  const th_nameT id_qualified = th_tokeniser_scope_values_pull(&tokeniser->scope);
  if(!id_qualified){                      // DEBUG: hopefully this never happens.
    fputs("get rekt rofl", stderr);
    *(volatile uint8_t*)NULL = 67;
  }
  const th_variableT* const restrict var_qualified = th_variable_search(tokeniser->variables, id_qualified);
  curr->data._funcall.args[0] = th_ast_clone(var_qualified->internal.type->tree);
  th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)top);
  return code;
}

#endif
