#ifndef TH_COMMON_VARIABLES_CTX_H_INCLUDED
#define TH_COMMON_VARIABLES_CTX_H_INCLUDED

#include "../tok.h"                         // nameT & frens.
#include "../ast/ctx.h"                     // abstract syntax tree.
#include "../linking/rc.h"                  // reference-counted strings.
#include "../linking/vfastarr.h"            // vfastarr stuff.
#include "../linking/vfastrht/vfastrht.h"   // vfastrhtT type & functions.

// stdlib includes.
#include "uchar.h"                // wide char types.

// POSIX includes.
#include "sys/types.h"            // ssize_t.

typedef struct{
  th_astT* tree;
  uint32_t rc;                    // reference count.
} th_type__internalT;

typedef enum: uint8_t{
  TH_VARSTATE__NONE      = 0,
  TH_VARSTATE__FREEALL   = 1<<0,
  TH_VARSTATE__FREENAME  = 1<<1,
  TH_VARSTATE__RVALUE    = 1<<2,
  TH_VARSTATE__IMMEDIATE = 1<<3,
  TH_VARSTATE__COMPOUNDQ = 1<<4,         // to support compound qualifiers.
} th_variable_stateT;

typedef struct th_variableS th_variableT;

// the following are all the type primitives in Theorems:
//  types, represented as an AST.
//  dependent pairs.
// product types are represented through the AST.
// normal product elements are represented as dependent pairs with 'type' being a constant and not of function type.

// internal representation/actual contents of variables & types.
typedef union{
  uintmax_t u;
  intmax_t i;
  double f;

  bool b;
  uintptr_t p;

  struct{
    th_variableT* pr0;                    // projection 0.
    th_variableT* pr1;                    // projection 1.
    th_variableT* type;                   // type of pr1.
  } pair;
  th_type__internalT* type;
} th_variable__internalT;

struct th_variableS{
  const char* name;                       // string name of variable.
  th_variable__internalT internal;        // internal contents of variable.
  size_t s_name;                          // length of name in bytes.
  struct th_variableS* type;              // ptr to variable holding type.
  th_variable_stateT state;               // internal state of variable.
};

typedef struct{
  vfastrhtT* correspondences;
  th_nameT id_name;
} th_variable_ctxT;

static th_variableT* th_variable_add(
  th_variable_ctxT* const restrict ctx,
  const th_nameT id, const char* const restrict name, const size_t s_name,
  th_variableT* const type, const th_variable_stateT state
);

#endif
