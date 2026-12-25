#ifndef TH_COMMON_AST_FWD_H_INCLUDED
#define TH_COMMON_AST_FWD_H_INCLUDED

typedef struct th_astS th_astT;

static void th_ast_destroy(th_astT* const restrict node);
static th_astT* th_ast_acquire(th_astT* const restrict node);

typedef struct th_ast_ubstS th_ast_ubstT;
typedef struct th_ast_bbstS th_ast_bbstT;

static void th_ast_ubst_destroy(th_ast_ubstT* const restrict node);
static void th_ast_bbst_destroy(th_ast_bbstT* const restrict node);

#endif
