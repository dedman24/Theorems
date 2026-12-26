#ifndef TH_COMMON_AST_FWD_H_INCLUDED
#define TH_COMMON_AST_FWD_H_INCLUDED

// stdlib includes.
#include "stdint.h"               // uint32_t.

// is a uint32_t cutting it close?
// have you seen a program with more than 4B AST nodes in a single TU? no? then it isn't 'cutting it close'.
typedef uint32_t th_ast_idT;

typedef struct th_astS th_astT;

static void th_ast_destroy(th_astT* const restrict node);
static bool th_ast_deacquire(th_astT* const restrict node);
static th_astT* th_ast_acquire(th_astT* const restrict node);

typedef struct th_ast_ubstS th_ast_ubstT;
typedef struct th_ast_bbstS th_ast_bbstT;

static void th_ast_ubst_destroy(th_ast_ubstT* const restrict node);
static void th_ast_bbst_destroy(th_ast_bbstT* const restrict node);

#endif
