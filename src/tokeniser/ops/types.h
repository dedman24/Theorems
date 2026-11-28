#ifndef CTH_TOKENISER_OPS_TYPES_H_INCLUDED
#define CTH_TOKENISER_OPS_TYPES_H_INCLUDED

// special-case tokeniser type handler/s.
// called whenever a bracket is encountered after a type, or (TBA) inside a 'theorem' statement.
// supports:
//  - declarations.
//  - types expressed by themselves.
// only for the modest price of free.99$!
// with this, we should be done with what I consider the 'hard stuff'.

#include "qualifs.h"                      // cth_tok__get_qualif_id.
#include "../tokeniser/tokeniser.h"       // tokeniser ctx & similar.

// called whenever the 'type-(' sequence is encountered.
// expects top of values to be type.
// assumes 'code' points to char after first opened round bracket.
// NOTE: currently does not support user-defined 'qualifiers-as-functions', but it'd require very little.
// I want to focus on correctness first.
static const char* cth_tokeniser__type_handler(
  cth_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, cth_error_ctxT* const restrict err
){
// process entry, add to ast.
// go one step inside.
//
// top ~ top node, actual final type.
// curr ~ current node we're handling, which may or may not be top.
// data always added to `curr->data._funcall.args[0]`.
  cth_astT *top = NULL, *curr = NULL;
  for(unsigned level = 1; level != 0;){         // I don't want 'level' to be in any other scope.
    size_t len;
    const cth_tokT tok = cth_tok(code, &len);
    if(tok == CTH_TOK__OPENED_ROUND_BRACKET){ level++; code += len; continue; }
    if(tok == CTH_TOK__CLOSED_ROUND_BRACKET){ level--; code += len; continue; }
    if(
      tok == CTH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == CTH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == CTH_TOK__WHITESPACE ||
      tok == CTH_TOK__NEWLINE
    ){
      code = cth_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    const cth_nameT qualif = tok == CTH_TOK__NAME? cth_name_search(&tokeniser->scope, code, len): cth_tok__get_qualif_id(tok);
    if(!qualif)
      cth_error_report(CTH_ERROR__QUALIFIER_NONE, CTH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    if(!top){
      top = cth_ast_init__weak(CTH_TOK__FUNCALL, tokeniser->line, tokeniser->offset, CTH_AST__FUNCALL);
      top->data._funcall.fun = cth_ast_init(qualif, 0, 0, CTH_AST__ID);
      top->data._funcall.args = vfastarr_init_explicit(1, 1, sizeof *top->data._funcall.args);
      curr = top;
    }
    else
      curr = cth_type__ast_init_lower(curr, qualif);
    code += len;
  }
// checks if followed by function or array specifier.
  
  while(1){
    size_t len;
    const cth_tokT tok = cth_tok(code, &len);
    if(
      tok == CTH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == CTH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == CTH_TOK__WHITESPACE ||
      tok == CTH_TOK__NEWLINE
    ){
      code = cth_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }
    const cth_nameT qualif = tok == CTH_TOK__NAME? cth_name_search(&tokeniser->scope, code, len): cth_tok__get_qualif_id(tok);
    if(!qualif) break;

    curr = cth_type__ast_init_lower(curr, qualif);
    code += len;
    break;
  }
  const cth_nameT id_qualified = cth_tokeniser_scope_values_pull(&tokeniser->scope);
  if(!id_qualified){                      // DEBUG: hopefully this never happens.
    fputs("get rekt rofl", stderr);
    *(volatile uint8_t*)NULL = 67;
  }
  const cth_variableT* const restrict var_qualified = cth_variable_search(tokeniser->variables, id_qualified);
  curr->data._funcall.args[0] = cth_ast_clone(var_qualified->internal.type->tree);
  cth_tokeniser_scope_values_push(&tokeniser->scope, (cth_nameT)top);
  return code;
}

#endif
