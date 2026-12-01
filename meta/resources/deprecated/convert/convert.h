#ifndef TH_CONVERT_H_INCLUDED
#define TH_CONVERT_H_INCLUDED

// converts th program to C equivalent.
// can be done almost 1:1 because the two programming languages are so similar.
// resulting code might require some formatting, but it it always guaranteed to be valid C code.

// TODO: ensure it works lel.

#include "../common/_common.h"          // file handling & similar.

static th_outputT th_convert(th_outputT out, th_astT* const restrict node, th_variable_ctxT* const restrict variables);

static th_outputT th_convert__id(th_outputT out, th_astT* const restrict node, th_variable_ctxT* const restrict variables){
  th_variableT* const restrict var = th_variable_search(variables, node->data.id);
  return vfastarr_append(out, var->name, var->s_name);
}

static th_outputT th_convert__if(th_outputT out, th_astT* const restrict node, th_variable_ctxT* const restrict variables){
  const bool is_ternaryif = node->op == TH_TOK__QUESTION;
  if(!is_ternaryif)
    out = vfastarr_append_str(out, "if(");
  out = th_convert(out, node->data._if.condition, variables);
  out = vfastarr_append_str(out, is_ternaryif? "? ": ") ");
  out = th_convert(out, node->data._if.success, variables);
  if(node->data._if.failure){
    out = vfastarr_append_str(out, is_ternaryif? " : ": " else ");
    out = th_convert(out, node->data._if.failure, variables);
  }
  return out;
}

static th_outputT th_convert__for(th_outputT out, th_astT* const restrict node, th_variable_ctxT* const restrict variables){
  out = vfastarr_append_str(out, "for(");
// initialisation.
  if(node->data._for.init){
    out = vfastarr_append_char(out, ' ');
    out = th_convert(out, node->data._for.init, variables);
  }
  out = vfastarr_append_char(out, ';');
// loop condition.
  if(node->data._for.condition){
    out = vfastarr_append_char(out, ' ');
    out = th_convert(out, node->data._for.condition, variables);
  }
  out = vfastarr_append_char(out, ';');
// update.
  if(node->data._for.update){
    out = vfastarr_append_char(out, ' ');
    out = th_convert(out, node->data._for.update, variables);
    out = vfastarr_append_char(out, ' ');
  }
  out = vfastarr_append_char(out, ')');
// final code.
  return th_convert(out, node->data._for.code, variables);
}

// returns C program equivalent to th program.
// on first run, set 'out' to NULL.
static th_outputT th_convert(th_outputT out, th_astT* const restrict node, th_variable_ctxT* const restrict variables){
  if(!out) out = vfastarr_init(sizeof(char));

  switch(node->type){
    case TH_AST__ID: out = th_convert__id(out, node, variables); break;
    case TH_AST__IF: out = th_convert__if(out, node, variables); break;
    case TH_AST__FOR: out = th_convert__for(out, node, variables); break;
    case TH_AST__DEFER:
    case TH_AST__WHILE:
    case TH_AST__SWITCH:
    case TH_AST__UNARY:
    case TH_AST__BINARY:
    case TH_AST__FUNCALL:
    case TH_AST__PROGRAM:
    case TH_AST__DECLARATION:
  }
  return out;
}

#endif
