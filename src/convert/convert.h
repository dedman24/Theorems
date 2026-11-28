#ifndef CTH_CONVERT_H_INCLUDED
#define CTH_CONVERT_H_INCLUDED

// converts cth program to C equivalent.
// can be done almost 1:1 because the two programming languages are so similar.
// resulting code might require some formatting, but it it always guaranteed to be valid C code.

// TODO: ensure it works lel.

#include "../common/_common.h"          // file handling & similar.

static cth_outputT cth_convert(cth_outputT out, cth_astT* const restrict node, cth_variable_ctxT* const restrict variables);

static cth_outputT cth_convert__id(cth_outputT out, cth_astT* const restrict node, cth_variable_ctxT* const restrict variables){
  cth_variableT* const restrict var = cth_variable_search(variables, node->data.id);
  return vfastarr_append(out, var->name, var->s_name);
}

static cth_outputT cth_convert__if(cth_outputT out, cth_astT* const restrict node, cth_variable_ctxT* const restrict variables){
  const bool is_ternaryif = node->op == CTH_TOK__QUESTION;
  if(!is_ternaryif)
    out = vfastarr_append_str(out, "if(");
  out = cth_convert(out, node->data._if.condition, variables);
  out = vfastarr_append_str(out, is_ternaryif? "? ": ") ");
  out = cth_convert(out, node->data._if.success, variables);
  if(node->data._if.failure){
    out = vfastarr_append_str(out, is_ternaryif? " : ": " else ");
    out = cth_convert(out, node->data._if.failure, variables);
  }
  return out;
}

static cth_outputT cth_convert__for(cth_outputT out, cth_astT* const restrict node, cth_variable_ctxT* const restrict variables){
  out = vfastarr_append_str(out, "for(");
// initialisation.
  if(node->data._for.init){
    out = vfastarr_append_char(out, ' ');
    out = cth_convert(out, node->data._for.init, variables);
  }
  out = vfastarr_append_char(out, ';');
// loop condition.
  if(node->data._for.condition){
    out = vfastarr_append_char(out, ' ');
    out = cth_convert(out, node->data._for.condition, variables);
  }
  out = vfastarr_append_char(out, ';');
// update.
  if(node->data._for.update){
    out = vfastarr_append_char(out, ' ');
    out = cth_convert(out, node->data._for.update, variables);
    out = vfastarr_append_char(out, ' ');
  }
  out = vfastarr_append_char(out, ')');
// final code.
  return cth_convert(out, node->data._for.code, variables);
}

// returns C program equivalent to cth program.
// on first run, set 'out' to NULL.
static cth_outputT cth_convert(cth_outputT out, cth_astT* const restrict node, cth_variable_ctxT* const restrict variables){
  if(!out) out = vfastarr_init(sizeof(char));

  switch(node->type){
    case CTH_AST__ID: out = cth_convert__id(out, node, variables); break;
    case CTH_AST__IF: out = cth_convert__if(out, node, variables); break;
    case CTH_AST__FOR: out = cth_convert__for(out, node, variables); break;
    case CTH_AST__DEFER:
    case CTH_AST__WHILE:
    case CTH_AST__SWITCH:
    case CTH_AST__UNARY:
    case CTH_AST__BINARY:
    case CTH_AST__FUNCALL:
    case CTH_AST__PROGRAM:
    case CTH_AST__DECLARATION:
  }
  return out;
}

#endif
