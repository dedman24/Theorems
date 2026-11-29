#ifndef TH_TOKENISER_OPS_DECL_H_INCLUDED
#define TH_TOKENISER_OPS_DECL_H_INCLUDED

#include "_includes.h"

#include "qualifs.h"                                  // th_tokeniser_op__qualifier.
#include "../../interpreter/ops/typecheck.h"          // typechecking.

// declaration handling was a mess; this function streamlines all of it.

static const char* th_tokeniser_op__name(
  th_tokeniserT* const restrict tokeniser, const char* const restrict code, const size_t len,
  rcT* const restrict path, th_error_ctxT* const restrict err
);

struct th_tokeniser_op__declaration_master_typeS{
  th_nameT id;
  th_variableT* var;
};

// obtains master type in declaration from variable holding normal type.
// a 'master type' is everything before a '*', '&', '[]' and so on; it is just the type that C extends to all members of a declaration.
// idk if this makes sense, it does in my head :PPP.
static struct th_tokeniser_op__declaration_master_typeS th_tokeniser_op__declaration_master_type(
  th_tokeniserT* const restrict tokeniser, th_variableT* const var
){
  th_type__internalT* const c_internal = th_type__internal_make_master(var->internal.type);

  const th_nameT id_master = th_variable_name(tokeniser->variables);
  th_variableT* var_master = th_variable_add(tokeniser->variables, id_master, NULL, 0, th_typevar(TH_TYPE__TYPE), TH_VARSTATE__NONE);
  var_master->internal.type = c_internal;
  return (struct th_tokeniser_op__declaration_master_typeS){ .id = id_master, .var = var_master };
}

// handles declarations & their syntax.
static const char* th_tokenise__declarations(
  th_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// parse type:
//  push low-prio token.
//  check that there's only 1tok & 0ops, error out otherwise.
//  ast_node :: th_astT* = switch value~top() & 1
//    0 -> value~top(),
//    1 -> make_ast(value~top());
// parse name, put in proper position.
// take token; all must be whitespace || comments.
//  repeat until we reach TH_TOK__COMMA, TH_TOK__SEMICOLON or TH_TOK__ASSIGNMENT.
// if(tok == TH_TOK__ASSIGNMENT) all following is expression for assignment; handle it until COMMA or SEMICOLON is reached.
  th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);

  const size_t s_values = th_tokeniser_scope_values_sizeof(&tokeniser->scope),
               s_ops = th_tokeniser_scope_ops_sizeof(&tokeniser->scope);
  if(s_values != sizeof(th_nameT) || s_ops != 0){
    th_error_report(TH_ERROR__DECLARATION_WRONG, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return code + strcspn(code, ";");
  }
// used to track current variable type.
  th_nameT id_type = th_tokeniser_scope_values_pull(&tokeniser->scope);
  th_variableT* var_type = th_variable_search(tokeniser->variables, id_type);
// used to track 'master' type.
  const struct th_tokeniser_op__declaration_master_typeS master = th_tokeniser_op__declaration_master_type(tokeniser, var_type);

  th_astT* const restrict decl = th_ast_init(TH_TOK__DECLARATION, tokeniser->line, tokeniser->offset, TH_AST__DECLARATION);
// declarations are modelled as a state machine.
// diagram:
//  NAME --TH_TOK__NAME-> ASSIGN --TH_TOK__ASSIGNMENT-> EXPR --TH_TOK__SEMICOLON-> QUIT
//   ^------------------- TH_TOK__COMMA -----------------+-|
  enum{ NAME, ASSIGN, EXPR } state = NAME;
// clears PREV_WAS_NAME bit, sets DECLARATION bit.
  th_tokeniser_scope_state_and(&tokeniser->scope, ~TH_TOKENISER__PREV_WAS_NAME);
// parse everything until comma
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

    if(state == NAME){
      state = ASSIGN;

      if(tok != TH_TOK__NAME){
        th_error_report(TH_ERROR__DECLARATION_EXPECTED_ID, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
        code += strcspn(code, ";");
        break;
      }
// note: to support compound qualifiers, this might have to be changed.
      const struct th_name_addS added = th_name_add(&tokeniser->scope, tokeniser->variables, code, len, TH_TYPE__NONE, TH_VARSTATE__NONE);
      if(!added.var){
        if(!th_qualifier_is__id(added.id)){
          th_error_report__str_size(TH_ERROR__DECLARATION_REDEFINITION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err, code, len);
          return code + strcspn(code, ";");
        }
        const struct th_tokeniser_op__qualifierS qualif = th_tokeniser_op__qualifier(tokeniser, added.id, added.var, id_type, var_type, true, path, err);
        id_type = qualif.id;
        var_type = qualif.var;
        continue;
      }

      added.var->type = var_type;
      decl->data._declaration.vars = vfastarr_append(decl->data._declaration.vars, &added.id, sizeof added.id);
      
      th_astT* const ast_type = th_ast_init(TH_TOK__NAME, tokeniser->line, tokeniser->offset, TH_AST__ID);
      ast_type->data.id = id_type;
      decl->data._declaration.types = vfastarr_append(decl->data._declaration.types, &ast_type, sizeof ast_type);
      var_type = master.var;
      id_type = master.id;

      code += len;
    }
    else if(state == ASSIGN){
// handles early exits due to smth like `i32 x;` or `i32 x, y;`.
      if(tok == TH_TOK__COMMA || tok == TH_TOK__SEMICOLON){
        th_astT* expr = NULL;
        decl->data._declaration.expr = vfastarr_append(decl->data._declaration.expr, &expr, sizeof expr);
// 'code += len;' must not be executed on TH_TOK__SEMICOLON due to how we handle it.
        if(tok == TH_TOK__SEMICOLON)
          break;
        code += len;
        state = NAME;
        continue;
      }

      code += len;
      state = EXPR;

      if(tok != TH_TOK__ASSIGNMENT){
        th_error_report(TH_ERROR__DECLARATION_EXPECTED_ID, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
        code += strcspn(code, ";");
        break;
      }
    }
    else if(state == EXPR){
      if(tok != TH_TOK__SEMICOLON && tok != TH_TOK__COMMA){
        code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
        continue;
      }
// NOTE: error is here!
      th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
      const th_nameT id = th_tokeniser_scope_values_pull(&tokeniser->scope);

      const size_t pos_top = vfastarr_elcnt(decl->data._declaration.expr, sizeof *decl->data._declaration.expr);
      th_astT* expr;
      if(id & 1){
        expr = th_ast_init(TH_TOK__NAME, tokeniser->line, tokeniser->offset, TH_AST__ID);
        expr->data.id = id;
      }
      else
        expr = (th_astT*)id;

      decl->data._declaration.expr = vfastarr_append(decl->data._declaration.expr, &expr, sizeof expr);

      if(tok == TH_TOK__COMMA){
        th_tokeniser_scope_state_and(&tokeniser->scope, ~TH_TOKENISER__PREV_WAS_NAME);
        code += len;
        state = NAME;
        continue;
      }
      if(tok == TH_TOK__SEMICOLON) break;
    }
  }

  th_tokeniser_scope_values_push(&tokeniser->scope, (th_nameT)decl);
  return code;
}

static const char* th_tokenise__typedefs(
  th_tokeniserT* const restrict tokeniser, const char* restrict code,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
// typedefs have the following structure:
//  typedef type new-name;
// they can be handled in a similar manner as declarations, only using the NAME and ASSIGN state.
// constructs master type.  
  while(1){
    size_t len;
    const th_tokT tok = th_tok(code, &len);
    if(
      tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == TH_TOK__WHITESPACE ||
      tok == TH_TOK__NEWLINE
    )
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
    else if(tok == TH_TOK__NAME){
      if(!th_name_search(&tokeniser->scope, code, len))        // microopt possible here :DDD.
        break;
      code = th_tokeniser_op__name(tokeniser, code, len, path, err);
    }
    else
      break;
  }

  th_tokeniser_dispatch(NULL, TH_TOK__DECLARATION, 0, tokeniser, path, err);
  const size_t s_values = th_tokeniser_scope_values_sizeof(&tokeniser->scope), s_ops = th_tokeniser_scope_ops_sizeof(&tokeniser->scope);
  if(s_values != sizeof(th_nameT) || s_ops != 0){
    th_error_report(TH_ERROR__TYPEDEF_WRONG, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
    return code + strcspn(code, ";");
  }
  th_nameT id_master = th_tokeniser_scope_values_pull(&tokeniser->scope);
  th_variableT* const var_master = th_variable_search(tokeniser->variables, id_master);

  th_nameT id_type = id_master;
  th_variableT* var_type = var_master;
// similar state machine as declarations.
// NAME --TH_TOK__NAME-> COMMA --TH_TOK__SEMICOLON-> QUIT
//  ^----------------------+-|
  enum{
    NAME,
    COMMA
  } state = NAME;

  th_tokeniser_scope_state_or(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME);
  while(1){
    size_t len;
    th_tokT tok = th_tok(code, &len);
    
    if(
      tok == TH_TOK__OPENED_SINGLE_LINE_COMMENT ||
      tok == TH_TOK__OPENED_MULTI_LINE_COMMENT ||
      tok == TH_TOK__WHITESPACE ||
      tok == TH_TOK__NEWLINE
    ){
      code = th_tokeniser_dispatch(code, tok, len, tokeniser, path, err);
      continue;
    }

    if(state == NAME){
      th_nameT exists;
// token-like qualifier, tries adding to variable.
      if(tok != TH_TOK__NAME){
        const th_nameT id_qualif = th_tok__get_qualif_id(tok);
        if(!id_qualif){
          th_error_report(TH_ERROR__TYPEDEF_EXPECTED_ID, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err);
          return code + strcspn(code, ";");
        }
        th_variableT* const var_qualif = th_variable_search(tokeniser->variables, id_qualif);
        const struct th_tokeniser_op__qualifierS qualif = th_tokeniser_op__qualifier(
          tokeniser,
          id_qualif, var_qualif,
          id_type, var_type,
          true, path, err
        );
        id_type = qualif.id;
        var_type = qualif.var;
      }
// name-like qualifier, tries adding to variable.
      else if((exists = th_name_alias(&tokeniser->scope, code, len, id_type))){
        if(!th_qualifier_is__id(exists)){
          th_error_report__str_size(TH_ERROR__TYPEDEF_REDEFINITION, TH_ERROR__COMPILER, path, tokeniser->line, tokeniser->offset, err, code, len);
          return code + strcspn(code, ";");
        }
        th_variableT* const var_exists = th_variable_search(tokeniser->variables, exists);
        const struct th_tokeniser_op__qualifierS qualif = th_tokeniser_op__qualifier(tokeniser, exists, var_exists, id_type, var_type, true, path, err);
        id_type = qualif.id;
        var_type = qualif.var;
      }
// we add our entry as an alias of the type 'var_type' using th_name_alias.
      else{
        var_type = var_master;
        id_type = id_master; 
        state = COMMA;
      }
      th_tokeniser_scope_state_or(&tokeniser->scope, TH_TOKENISER__PREV_WAS_NAME);
      code += len;
    }
    else{
      if(tok == TH_TOK__SEMICOLON) break;
      state = NAME;
      var_type = var_master;
      id_type = id_master;

      code += len;
    }
  }

  th_tokeniser_scope_state_and(&tokeniser->scope, ~TH_TOKENISER__PREV_WAS_NAME);
  return code;
}

#endif
