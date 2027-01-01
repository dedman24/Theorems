#ifndef TH_COMMON_VARIABLES_CTX_H_INCLUDED
#define TH_COMMON_VARIABLES_CTX_H_INCLUDED

#include "internal.h"                       // variable internal representation.

#include "../tok.h"                         // nameT & frens.
#include "../ast/fwd.h"                     // abstract syntax tree.
#include "../linking/rc.h"                  // reference-counted strings.
#include "../linking/vfastarr.h"            // vfastarr stuff.
#include "../linking/vfastrht/vfastrht.h"   // vfastrhtT type & functions.

// stdlib includes.
#include "uchar.h"                // wide char types.

// POSIX includes.
#include "sys/types.h"            // ssize_t.

typedef enum: uint8_t{
  TH_VARSTATE__NONE       = 0,
  TH_VARSTATE__FREEALL    = 1<<0,         // has to be freed in its entirety.
  TH_VARSTATE__FREENAME   = 1<<1,         // name has to be freed.
  TH_VARSTATE__RVALUE     = 1<<2,         // is an rvalue.
  TH_VARSTATE__IMMEDIATE  = 1<<3,         // is an immediate
  TH_VARSTATE__CONST      = 1<<4,         // is const.
  TH_VARSTATE__FUNCTION   = 1<<5,         // is a function parameter.
  TH_VARSTATE__EFFICIENT  = 1<<6          // has efficient internal representation.
} th_variable_stateT;

typedef struct th_variableS th_variableT;

// I tried so hard to keep variableS without a nameT field.
// it was function normalisation that defeated me.

struct th_variableS{
  th_variable_internalT internal;         // internal contents of variable.
  th_astT* type;                          // ptr to astT of type.
  const char* name;                       // string name of variable.
  uint32_t s_name;                        // length of name in bytes.
  th_variable_stateT state;               // internal state of variable.
  th_nameT replacement;                   // used in normalisation.
};

typedef struct{
  vfastrhtT* correspondences;
  th_ast_bbstT* b_ops[TH_TOK__BINARY_OPS_CNT];
  th_ast_ubstT* u_ops[TH_TOK__UNARY_OPS_CNT];
  th_ast_ubstT* _if;
  th_nameT id_name;
} th_variable_ctxT;

static inline size_t th_variable_ctx_b_ops_idx(const th_tokT op){
  return op;
}

static inline size_t th_variable_ctx_u_ops_idx(const th_tokT op){
  return op - TH_TOK__UNARY_START;
}

static th_variableT* th_variable_add(
  th_variable_ctxT* const restrict ctx,
  const th_nameT id, const char* const restrict name, const size_t s_name,
  th_astT* const restrict type, const th_variable_stateT state
);

enum{
  TH_TYPE__TYPE          = 1,
  TH_TYPE__START         = 3,
};

// possibly avoid c-like type names?
const char* const restrict th_type__string = "type";
th_variableT* th_type__var;

#endif
