#ifndef TH_NORMALISE_OPS__RTYPE_H_INCLUDED
#define TH_NORMALISE_OPS__RTYPE_H_INCLUDED

#include "../../common/ast/fwd.h"

// stdlib includes.
#include "stddef.h"           // NULL.

// there comes a moment in C programming where you stop needing standard libraries because you've stopped relying on such low level primitives.
// I've reached that moment a long while ago, this is the first time in a while I've written 'stdlib includes'.

typedef struct{
  th_astT* ast;
  enum{
    TH_NORM__NONE  = 0,
    TH_NORM__SELF  = (1<<0),
    TH_NORM__STUCK = (1<<1)
  } flags;
} th_normalise_rT;

static inline th_normalise_rT th_normalise_r_clone(const th_normalise_rT r){
  return (th_normalise_rT){ .ast = th_ast_acquire(r.ast), .flags = r.flags };
}

// acquires node it puts in th_normalise_rT.
static inline th_normalise_rT th_normalise_r_make(th_astT* const restrict node, const int flags){
  return (th_normalise_rT){ .ast = th_ast_acquire(node), .flags = flags};
}

static inline th_normalise_rT th_normalise_r_make__noacq(th_astT* const restrict node, const int flags){
  return (th_normalise_rT){ .ast = node, .flags = flags};
}

static inline void th_normalise_r_destroy(const th_normalise_rT r){
  th_ast_destroy(r.ast);
}

static inline bool th_normalise_r_populated(const th_normalise_rT r){
  return r.ast != NULL;
}

#endif
