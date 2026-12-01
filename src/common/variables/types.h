#ifndef TH_COMMON_VARIABLES_DEFINITIONS_H_INCLUDED
#define TH_COMMON_VARIABLES_DEFINITIONS_H_INCLUDED

#include "../tok.h"                 // nameT & frens.
#include "../ast/ast.h"             // ast stuff.
#include "../linking/vfastarr.h"    // vfastarr stuff.

// stdlib includes.
#include "string.h"                 // strlen.

// default types for the 'Theorems' programming language.
enum{
// all must be odd.
  TH_TYPE_MIN            = 1,                  // all predefined TH types are in the interval [TH_TYPE_MIN, TH_TYPE_MAX).
  TH_TYPE__CHAR8         = 1,                  // starts from 1 or otherwise encounters issues.
  TH_TYPE__CHAR16        = 3,
  TH_TYPE__CHAR32        = 7,
  TH_TYPE__STRING        = 5,

  TH_TYPE__U8            = 9,
  TH_TYPE__U16           = 11,
  TH_TYPE__U32           = 13,
  TH_TYPE__U64           = 15,

  TH_TYPE__I8            = 17,
  TH_TYPE__I16           = 19,
  TH_TYPE__I32           = 21,
  TH_TYPE__I64           = 23,

  TH_TYPE__F8            = 25,
  TH_TYPE__F16           = 27,
  TH_TYPE__F32           = 29,
  TH_TYPE__F64           = 31,

  TH_TYPE__SSIZE         = 33,
  TH_TYPE__SIZE          = 35,

  TH_TYPE__SIGNED        = 37,
  TH_TYPE__UNSIGNED      = 39,

  TH_TYPE__BOOLEAN       = 41,
  TH_TYPE__TYPE          = 43,

  TH_TYPE__VOID          = 45,

  TH_TYPE_MAX            = 47,
};

// 'bool' considered integer type for C compatibility.
static bool th_type__isint(const th_nameT type){
  return
    type >= TH_TYPE__CHAR8 && type <= TH_TYPE__CHAR32 ||
    type >= TH_TYPE__U8    && type <= TH_TYPE__I64;    
}

// possibly avoid c-like type names?
const char* const restrict th_type__strings[] = {
  [TH_TYPE__CHAR8]         = "char8_t",
  [TH_TYPE__CHAR16]        = "char16_t",
  [TH_TYPE__CHAR32]        = "char32_t",
  [TH_TYPE__STRING]        = "string",

  [TH_TYPE__U8]            = "u8",
  [TH_TYPE__U16]           = "u16",
  [TH_TYPE__U32]           = "u32",
  [TH_TYPE__U64]           = "u64",

  [TH_TYPE__I8]            = "i8",
  [TH_TYPE__I16]           = "i16",
  [TH_TYPE__I32]           = "i32",
  [TH_TYPE__I64]           = "i64",

  [TH_TYPE__F8]            = "f8",
  [TH_TYPE__F16]           = "f16",
  [TH_TYPE__F32]           = "f32",
  [TH_TYPE__F64]           = "f64",

  [TH_TYPE__SSIZE]         = "ssize_t",
  [TH_TYPE__SIZE]          = "size_t",

  [TH_TYPE__SIGNED]        = "signed",
  [TH_TYPE__UNSIGNED]      = "unsigned",

  [TH_TYPE__BOOLEAN]       = "bool",
  [TH_TYPE__TYPE]          = "type",

  [TH_TYPE__VOID]          = "void",
};

// NEVER TOUCH THIS!!!
th_variableT* th_type__var_arr[TH_TYPE_MAX/2];

static th_variableT* th_typevar(const th_nameT name){
  if(name >= TH_TYPE_MAX) return NULL;
  return th_type__var_arr[name/2];
}

static th_type__internalT* th_type__internal_init(){
  th_type__internalT* const restrict t = malloc(sizeof(*t));
  
  t->tree = NULL;
  t->rc = 1;

  return t;
}

static th_type__internalT* th_type__internal_init__id(const th_nameT id){
  th_type__internalT* const restrict t = malloc(sizeof(*t));
// sets t->tree to this node.
  t->tree = th_ast_init_id(id, 0, 0);
  t->rc = 1;

  return t;
}

static th_type__internalT* th_type__internal_clone(th_type__internalT* const restrict src){
  th_type__internalT* const restrict dst = th_type__internal_init();

  dst->tree = th_ast_clone(src->tree);

  return dst;
}

static th_type__internalT* th_type__internal_acquire(th_type__internalT* const restrict t){
  t->rc++;
  return t;
}

static void th_type__internal_destroy(th_type__internalT* const restrict t){
  if(--t->rc) return;

  if(t->tree)
    th_ast_destroy(t->tree);
  free(t);
}

// adds type ast to funcall, returns said funcall.
static th_astT* th_type__ast_init(th_variableT* const restrict qualified, const th_nameT qualifier){
  th_astT* const restrict type = qualified->internal.type->tree;
  th_astT* const restrict funcall = th_ast_init__weak(TH_TOK__FUNCALL, 0, 0, TH_AST__FUNCALL);
  qualified->internal.type->tree = funcall;
  funcall->data._funcall.fun = th_ast_init_id(qualifier, 0, 0);
  funcall->data._funcall.arg = type;

  return funcall;
}

// adds funcall to type ast, returns said funcall.
static th_astT* th_type__ast_init_lower(th_astT* const restrict upper, const th_nameT id_lower){
  th_astT* const restrict lower = th_ast_init__weak(TH_TOK__FUNCALL, 0, 0, TH_AST__FUNCALL);
  lower->data._funcall.fun = th_ast_init_id(id_lower, 0, 0);
  lower->data._funcall.arg = lower;
  return lower;
}

#endif
