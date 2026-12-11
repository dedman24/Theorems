#ifndef TH_TYPECHECK_OPS_CTX_H_INCLUDED
#define TH_TYPECHECK_OPS_CTX_H_INCLUDED

#include "../../common/_common.h"

typedef struct{
  th_variable_ctxT* variables;
  th_ast_bbstT* b_ops[TH_TOK__BINARY_OPS_CNT];
  th_ast_ubstT* u_ops[TH_TOK__UNARY_OPS_CNT];
} th_typecheckerT;

static void th_typechecker_init(th_typecheckerT* const restrict tc, th_variable_ctxT* const restrict variables){
  tc->variables = variables;
  memset(tc->b_ops, 0, sizeof tc->b_ops);
  memset(tc->u_ops, 0, sizeof tc->u_ops);
}

static void th_typechecker_destroy(th_typecheckerT* const restrict tc){
  for(size_t i = 0; i < sizeof(tc->b_ops)/sizeof(*tc->b_ops); i++)
    th_ast_bbst_destroy(tc->b_ops[i]);
  for(size_t i = 0; i < sizeof(tc->u_ops)/sizeof(*tc->u_ops); i++)
    th_ast_ubst_destroy(tc->u_ops[i]);
}

#endif
