#ifndef TH_INTERPRETER_OPS_H_INCLUDED
#define TH_INTERPRETER_OPS_H_INCLUDED

// all th ops.

#include "if.h"
#include "xof.h"
#include "decl.h"
#include "misc.h"
#include "binary.h"
#include "assign/ops.h"
#include "short-circuit.h"
#include "assign/assignment.h"

typedef th_variableT* (*th_ast__functionT)(const th_astT* const restrict node, th_variable_ctxT* const restrict variables, rcT* const restrict path, th_error_ctxT* const restrict err);

const th_ast__functionT th_ast__functions[] = {
  [TH_TOK__NAME]                 = th_op__name,

  [TH_TOK__COMMA]                = th_op__comma,
  [TH_TOK__TYPEIS]               = th_op__typeis,
  [TH_TOK__TYPEISNT]             = th_op__typeisnt,
  [TH_TOK__ISTYPE]               = th_op__istype,

  [TH_TOK__ASSIGNMENT]           = th_op__assignment,
  [TH_TOK__ASSIGN_STAR]          = th_op__assign_mul,
  [TH_TOK__ASSIGN_SLASH]         = th_op__assign_div,
  [TH_TOK__ASSIGN_PERCENT]       = th_op__assign_mod,
  [TH_TOK__ASSIGN_PLUS]          = th_op__assign_add,
  [TH_TOK__ASSIGN_MINUS]         = th_op__assign_sub,
  [TH_TOK__ASSIGN_AMPERSAND]     = th_op__assign_and,
  [TH_TOK__ASSIGN_CARAT]         = th_op__assign_xor,
  [TH_TOK__ASSIGN_BAR]           = th_op__assign_or,
  [TH_TOK__ASSIGN_SHL]           = th_op__assign_shl,
  [TH_TOK__ASSIGN_SHR]           = th_op__assign_shr,
  [TH_TOK__ASSIGN_ROL]           = th_op__assign_rol,
  [TH_TOK__ASSIGN_ROR]           = th_op__assign_ror,

  [TH_TOK__ORL]                  = th_op__orl,
  [TH_TOK__XORL]                 = th_op__xorl,
  [TH_TOK__ANDL]                 = th_op__andl,

  [TH_TOK__PLUS]                 = th_op__add,

  [TH_TOK__UNARY_TYPEOF]         = th_op__typeof,

};

#endif
