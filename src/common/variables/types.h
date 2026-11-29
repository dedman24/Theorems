#ifndef TH_COMMON_VARIABLES_DEFINITIONS_H_INCLUDED
#define TH_COMMON_VARIABLES_DEFINITIONS_H_INCLUDED

#include "ctx.h"                    // variable contexts.
#include "../tok.h"                 // nameT & frens.
#include "../linking/vfastarr.h"    // vfastarr stuff.
#include "../../interpreter/ast.h"  // abstract syntax tree.

// stdlib includes.
#include "string.h"                 // strlen.

// types defined when initialising value ctx.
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
// simple C types.
  TH_TYPE__CHAR          = 33,
  TH_TYPE__SCHAR         = 35,
  TH_TYPE__UCHAR         = 37,
  TH_TYPE__SHORT         = 39,
  TH_TYPE__USHORT        = 41,
  TH_TYPE__INT           = 43,
  TH_TYPE__UINT          = 45,
  TH_TYPE__LONG          = 47,
  TH_TYPE__ULONG         = 49,
  TH_TYPE__LONG_LONG     = 51,
  TH_TYPE__ULONG_LONG    = 53,
  TH_TYPE__FLOAT         = 55,
  TH_TYPE__DOUBLE        = 57,
  TH_TYPE__LONG_DOUBLE   = 59,

  TH_TYPE__SSIZE         = 61,
  TH_TYPE__SIZE          = 63,

  TH_TYPE__SIGNED        = 65,
  TH_TYPE__UNSIGNED      = 67,

  TH_TYPE__BOOLEAN       = 69,
  TH_TYPE__TYPE          = 71,
  TH_TYPE__QUALIFIER     = 73,
  TH_TYPE__NULLPTR       = 75,

  TH_TYPE__NONE          = 77,

  TH_TYPE_MAX            = 79,
};

// 'bool' considered integer type for C compatibility.
static bool th_type__isint(const th_nameT type){
  return
    type >= TH_TYPE__CHAR8 && type <= TH_TYPE__CHAR32 ||
    type >= TH_TYPE__U8    && type <= TH_TYPE__I64    ||
    type >= TH_TYPE__CHAR  && type <= TH_TYPE__BOOLEAN;
    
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

  [TH_TYPE__CHAR]          = "char",
  [TH_TYPE__SCHAR]         = "signed char",
  [TH_TYPE__UCHAR]         = "unsigned char",
  [TH_TYPE__SHORT]         = "short",
  [TH_TYPE__USHORT]        = "unsigned short",
  [TH_TYPE__INT]           = "int",
  [TH_TYPE__UINT]          = "unsigned int",
  [TH_TYPE__LONG]          = "long",
  [TH_TYPE__ULONG]         = "unsigned long",
  [TH_TYPE__LONG_LONG]     = "long long",
  [TH_TYPE__ULONG_LONG]    = "unsigned long long",
  [TH_TYPE__FLOAT]         = "float",
  [TH_TYPE__DOUBLE]        = "double",
  [TH_TYPE__LONG_DOUBLE]   = "long double",

  [TH_TYPE__SSIZE]         = "ssize_t",
  [TH_TYPE__SIZE]          = "size_t",

  [TH_TYPE__SIGNED]        = "signed",
  [TH_TYPE__UNSIGNED]      = "unsigned",

  [TH_TYPE__BOOLEAN]       = "bool",
  [TH_TYPE__TYPE]          = "type",
  [TH_TYPE__QUALIFIER]     = "_Qualifier_t",               // for internal use only.
  [TH_TYPE__NULLPTR]       = "nullptr_t",                  // idk why someone would use it, bring more in line with C's nullptr_t type l8r on.

  [TH_TYPE__NONE]          = "ERROR",
};

// NEVER TOUCH THIS!!!
th_variableT* th_type__var_arr[TH_TYPE_MAX/2];

static th_variableT* th_typevar(const th_nameT name){
  if(name >= TH_TYPE_MAX) return NULL;
  return th_type__var_arr[name/2];
}

// technically supports user-defined qualifiers, but those are an abstract idea anyways.
enum{
  TH_QUALIFIER_MIN         = TH_TYPE_MAX,

  TH_QUALIFIER__CONST      = TH_QUALIFIER_MIN,
  TH_QUALIFIER__IMMUT      = TH_QUALIFIER__CONST + 2,
  TH_QUALIFIER__CONSTEXPR  = TH_QUALIFIER__IMMUT + 2,

  TH_QUALIFIER__PTR        = TH_QUALIFIER__CONSTEXPR + 2,
  TH_QUALIFIER__REF        = TH_QUALIFIER__PTR + 2,

  TH_QUALIFIER_MAX         = TH_QUALIFIER__REF + 2,
};

static bool th_qualifier_is__id(const th_nameT id){
  return id < TH_QUALIFIER_MIN || id > TH_QUALIFIER_MAX;
}

static bool th_qualifier__isdecl(const th_nameT qualif){
  return qualif >= TH_QUALIFIER__CONST && qualif <= TH_QUALIFIER__CONSTEXPR;
}

// only predefined types are _Qualifier_t-typed.
const char* const restrict th_qualifier__strings[] = {
  [TH_QUALIFIER__CONST]            = "const",
  [TH_QUALIFIER__IMMUT]            = "immut",
  [TH_QUALIFIER__CONSTEXPR]        = "constexpr",
  [TH_QUALIFIER__PTR]              = "*",
  [TH_QUALIFIER__REF]              = "&"
};

static th_type__internalT* th_type__internal_init(){
  th_type__internalT* const restrict t = malloc(sizeof(*t));
  
  t->tree = NULL;
  t->rc = 1;

  return t;
}

static th_type__internalT* th_type__internal_init__id(const th_nameT id){
  th_type__internalT* const restrict t = malloc(sizeof(*t));
// sets t->tree to this node.
  t->tree = th_ast_init(TH_TOK__NAME, 0, 0, TH_AST__ID);
  t->tree->data.id = id;

  t->rc = 1;

  return t;
}

static th_type__internalT* th_type__internal_clone(th_type__internalT* const restrict src){
  th_type__internalT* const restrict dst = th_type__internal_init();

  dst->tree = th_ast_clone(src->tree);

  return dst;
}

// clones internal type, makes it a 'master type'.
static th_type__internalT* th_type__internal_make_master(th_type__internalT* const restrict src){
  th_type__internalT* const restrict dst = th_type__internal_init();
  dst->tree = th_ast_clone(src->tree);
  th_astT *node = dst->tree, *target = NULL, *const top = dst->tree;

  while(node->type != TH_AST__ID){
    if(
      node->data._funcall.fun->data.id == TH_QUALIFIER__PTR ||
      node->data._funcall.fun->data.id == TH_QUALIFIER__REF
    ){
      target = node->data._funcall.args[0];
      break;
    }
    node = node->data._funcall.args[0];
  }
EXIT_WHILE:
  if(target)
    th_ast_destroy_section(top, target);
  else
    target = top;

  dst->tree = target;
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
  funcall->data._funcall.args = vfastarr_init_explicit(1, 1, sizeof(*funcall->data._funcall.args));
  funcall->data._funcall.args[0] = type;

  return funcall;
}

// adds funcall to type ast, returns said funcall.
static th_astT* th_type__ast_init_lower(th_astT* const restrict upper, const th_nameT id_lower){
  th_astT* const restrict lower = th_ast_init__weak(TH_TOK__FUNCALL, 0, 0, TH_AST__FUNCALL);
  lower->data._funcall.fun = th_ast_init_id(id_lower, 0, 0);
  lower->data._funcall.args = vfastarr_init_explicit(1, 1, sizeof *lower->data._funcall.args);
  upper->data._funcall.args[0] = lower;
  return lower;
}

#endif
