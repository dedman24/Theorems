#ifndef TH_VARIABLE_INTERNAL_H_INCLUDED
#define TH_VARIABLE_INTERNAL_H_INCLUDED

#include "../ast/fwd.h"

// stdlib includes.
#include "stdint.h"

typedef struct{
  union{
    uintmax_t u;
    intmax_t i;
    double f;
    void* p;
  } efficient;                  // efficient internal representation of variables, relies on runtime system.
  th_astT* canonical;           // inefficient but strict & formal representation of variables.
} th_variable_internalT;

#define TH_VARIABLE_INTERNAL_INITIALISER ((th_variable_internalT){.canonical = NULL})

static inline th_variable_internalT th_variable_internal_init__canonical(th_astT* const restrict canonical){
  return (th_variable_internalT){ .canonical = th_ast_acquire(canonical) };
}


static inline th_variable_internalT th_variable_internal_acquire(th_variable_internalT internal){
  return (th_variable_internalT){ .efficient = internal.efficient, .canonical = th_ast_acquire(internal.canonical) };
}

static inline void th_variable_internal_destroy(th_variable_internalT internal){
  if(internal.canonical)
    th_ast_destroy(internal.canonical);
}

// makes internal variable canonical from non-canonical wherever canonical one is needed (and unpopulated).
static th_astT* th_variable_internal_canonise(th_variable_internalT* const restrict internal){
  if(internal->canonical) return internal->canonical;
}

#endif
