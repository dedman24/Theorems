#ifndef TH_COMMON_AST_CTX_H_INCLUDED
#define TH_COMMON_AST_CTX_H_INCLUDED

#include "fwd.h"                                      // fwd decl of astT.
#include "../tok.h"                                   // nameT.
#include "../fposT.h"                                 // fposT.
#include "../variables/ctx.h"
#include "../../normalise/ops/_rtype.h"               // normalise_rT.
#include "../../tokeniser/tokeniser/scope/ctx.h"      // scope ctx.

// those fwd declarations that only involve astT are in 'fwd.h'.
static void th_ast_clear_cached_norm(th_astT* const restrict node, const size_t lvl_curr);
static th_astT* th_ast_init_id(const th_nameT id, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);
static th_astT* th_ast_init_if(th_astT* const condition, th_astT* const success, th_astT* const failure, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);
static th_astT* th_ast_init_for(th_astT* const init, th_astT* const condition, th_astT* const update, th_astT* const code, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);
static th_astT* th_ast_init_unary(th_astT* const src, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);
static th_astT* th_ast_init_binary(th_astT* const s0, th_astT* const s1, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);
static th_astT* th_ast_init_program(const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);
static th_astT* th_ast_init_declaration(th_astT* const type, th_astT* const expr, th_variableT* const restrict var, const th_tokT tok, const th_fposT line, const th_fposT offset, th_tokeniser_scopeT* const restrict scope);

// is a uint32_t cutting it close?
// have you seen a program with more than 4B AST nodes in a single TU? no? then it isn't 'cutting it close'.
// actually effective range is 28b. is that enough? I doubt it, for _very large programs_.
typedef uint32_t th_ast_idT;

typedef struct{
  th_astT* condition;
  th_astT* success;
  th_astT* failure;
} th_ast__ifT;

typedef struct{
  th_astT* init;
  th_astT* condition;
  th_astT* update;
  th_astT* code;
} th_ast__forT;

typedef struct{
  th_astT* src;
} th_ast__unaryT;

typedef struct{
  th_astT* s0;                        // right argument.
  th_astT* s1;                        // left argument.
} th_ast__binaryT;

typedef struct{
  th_astT** program;                  // vfastarr.
} th_ast__programT;

typedef struct{
  th_astT* type;                      // type.
  th_astT* expr;                      // expression var is equal to.
  th_variableT* var;                  // variable itself.
} th_ast__declarationT;

// one for each possible representation an AST node takes.
typedef enum{
  TH_AST__ID,
  TH_AST__IF,
  TH_AST__FOR,
  TH_AST__UNARY,
  TH_AST__BINARY,
  TH_AST__PROGRAM,
  TH_AST__DECLARATION,
} th_ast_typeT;

struct th_astS{
// node metadata.
  int32_t rc;                          // reference count; to make tc cheaper we use a DAG instead of an AST, with CSE.
  th_ast_idT id;                       // ID of node itself, to aide with CSE.
  size_t lvl_scope;                    // scope level of node..
  th_normalise_rT cached_norm;         // cached normalisation of node.
// node data.
  th_tokT op;
  th_fposT line;
  th_fposT offset;
// tagged unions in C would also reduce how much one has to write -_-...
  th_ast_typeT type;
  union{
    th_nameT             id;           // TH_TOK__NAME, TH_TOK__VALUE, TH_TOK__CHAR, TH_TOK__STRING.
    th_ast__ifT          _if;          // if statements, ternary if.
    th_ast__forT         _for;         // for statements.
    th_ast__unaryT       _unary;       // unary ops.
    th_ast__binaryT      _binary;      // binary ops.
    th_ast__programT     program;      // all of the program.
    th_ast__declarationT _declaration; // variable declarations.
  } data;
};

#endif
