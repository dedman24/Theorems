#ifndef TH_COMMON_TOK_H_INCLUDED
#define TH_COMMON_TOK_H_INCLUDED

#include "fposT.h"        // fposT.

// stdlib includes.
#include "stddef.h"       // size_t, NULL.
#include "stdint.h"       // integer types.
#include "string.h"       // strncmp.

typedef uintptr_t th_nameT;

typedef enum{
  TH_TOK__SEMICOLON = 77,
  TH_TOK__PERCENT = 117,
  TH_TOK__STAR = 19,
  TH_TOK__ASSIGN_SHL = 50,
  TH_TOK__TYPEDEF = 51,
  TH_TOK__COMMA = 21,
  TH_TOK__OPENED_MULTI_LINE_COMMENT = 56,
  TH_TOK__ASSIGN_MINUS = 14,
  TH_TOK__DOUBLE_QUOTE = 23,
  TH_TOK__SHR = 16,
  TH_TOK__BACKSLASH = 25,
  TH_TOK__ELSE = 22,
  TH_TOK__MINUS = 27,
  TH_TOK__CLOSED_SQUARE_BRACKET = 29,
  TH_TOK__DO = 31,
  TH_TOK__WHILE = 85,
  TH_TOK__ANDL = 58,
  TH_TOK__CLOSED_CURLY_BRACKET = 33,
  TH_TOK__DEFER = 57,
  TH_TOK__ASSIGN_CARAT = 60,
  TH_TOK__ASSIGNMENT = 47,
  TH_TOK__OPENED_ANGLE_BRACKET = 87,
  TH_TOK__EXCLAMATION = 123,
  TH_TOK__XORL = 32,
  TH_TOK__CONTINUE = 1,
  TH_TOK__UNARY_DECREMENT = 68,
  TH_TOK__PREPROCESSOR = 125,
  TH_TOK__ARROW = 34,
  TH_TOK__INCLUDE = 10,
  TH_TOK__FOR = 66,
  TH_TOK__OPENED_SINGLE_LINE_COMMENT = 52,
  TH_TOK__NEQ = 126,
  TH_TOK__ASSIGN_PLUS = 41,
  TH_TOK__SHL = 0,
  TH_TOK__IF = 121,
  TH_TOK__RETURN = 3,
  TH_TOK__COLON = 127,
  TH_TOK__GTEQ = 108,
  TH_TOK__ASSIGN_SHR = 42,
  TH_TOK__PERIOD = 101,
  TH_TOK__ISTYPE = 8,
  TH_TOK__CARAT = 119,
  TH_TOK__TYPEISNT = 38,
  TH_TOK__ASSIGN_BAR = 37,
  TH_TOK__BAR = 73,
  TH_TOK__SORRY = 4,
  TH_TOK__ASSIGN_ROR = 55,
  TH_TOK__ORL = 114,
  TH_TOK__REFL = 107,
  TH_TOK__ASSIGN_PERCENT = 59,
  TH_TOK__ASSIGN_AMPERSAND = 9,
  TH_TOK__ROR = 62,
  TH_TOK__CLOSED_ANGLE_BRACKET = 103,
  TH_TOK__ERROR = 89,
  TH_TOK__SLASH = 11,
  TH_TOK__EQ = 88,
  TH_TOK__ROL = 78,
  TH_TOK__EXISTS = 84,
  TH_TOK__TILDE = 35,
  TH_TOK__UNRESOLVABLE = 2,
  TH_TOK__CASE = 5,
  TH_TOK__ASSIGN_STAR = 74,
  TH_TOK__OPENED_CURLY_BRACKET = 61,
  TH_TOK__TYPEIS = 40,
  TH_TOK__QUOTE = 91,
  TH_TOK__COUNTOF = 69,
  TH_TOK__UNARY_INCREMENT = 122,
  TH_TOK__OPENED_ROUND_BRACKET = 95,
  TH_TOK__QUESTION = 63,
  TH_TOK__SWITCH = 6,
  TH_TOK__ASSIGN_SLASH = 70,
  TH_TOK__ASSIGN_ROL = 71,
  TH_TOK__SIZEOF = 36,
  TH_TOK__TYPEOF = 24,
  TH_TOK__CLOSED_ROUND_BRACKET = 97,
  TH_TOK__BREAK = 43,
  TH_TOK__DEFAULT = 64,
  TH_TOK__OPENED_SQUARE_BRACKET = 93,
  TH_TOK__AMPERSAND = 17,
  TH_TOK__LTEQ = 116,
  TH_TOK__PLUS = 81,
  TH_TOK__NONE = 128,

  TH_TOK__DECLARATION,

  TH_TOK__UNARY_START,
  TH_TOK__UNARY_PLUS,
  TH_TOK__UNARY_MINUS,
  TH_TOK__UNARY_STAR,
  TH_TOK__UNARY_AMPERSAND,
  TH_TOK__UNARY_SIZEOF,
  TH_TOK__UNARY_TYPEOF,
  TH_TOK__UNARY_COUNTOF,
  TH_TOK__UNARY_END,

  TH_TOK__NAME,
  TH_TOK__VALUE,
  TH_TOK__CHAR,
  TH_TOK__STRING,
  TH_TOK__FUNCALL,

  TH_TOK__SPECIAL_IMPOSSIBILITY,
  TH_TOK__WHITESPACE,
  TH_TOK__NEWLINE
} th_tokT;

th_tokT th_tok(const char* const restrict str, size_t* const restrict len);

// NOTE: how do we handle certain C ops having different associativity directions (L->R vs R->L)?
typedef enum{
  TH_PRIORITY__LOWEST,                                     //
  TH_PRIORITY__SEMICOLON,                                  // ';'.
  TH_PRIORITY__DECLARATION,                                // variable declarations.
  TH_PRIORITY__COMMA,                                      // ','.
  TH_PRIORITY__TYPEIS,                                     // '::'.
  TH_PRIORITY__ASSIGNMENT,                                 // '='.
  TH_PRIORITY__IF,                                         // 'if', ternary if.
  TH_PRIORITY__LOGICAL_OR,                                 // '||'.
  TH_PRIORITY__LOGICAL_XOR,                                // '^^'.
  TH_PRIORITY__LOGICAL_AND,                                // '&&'.
  TH_PRIORITY__BITWISE_OR,                                 // '|'.
  TH_PRIORITY__BITWISE_XOR,                                // '^'.
  TH_PRIORITY__BITWISE_AND,                                // '&'.
  TH_PRIORITY__EQUALITY,                                   // '==', '!='.
  TH_PRIORITY__RELATIONS,                                  // '>', '>=', '<', '<='.
  TH_PRIORITY__SHIFTS,                                     // '<<', '>>', '<<<', '>>>'.
  TH_PRIORITY__SIMPLE_ARITH,                               // '+', binary '-'.
  TH_PRIORITY__COMPLEX_ARITH,                              // '*', '/', '%'.
  TH_PRIORITY__2,                                          // second highest priority level.
  TH_PRIORITY__1,                                          // highest priority level.
  TH_PRIORITY__HIGHEST                                     // highest priority level not assigned to operation; this and __LOWEST mght be useful.
} th_priorityT;

#ifndef TH_IMPLEMENTATION
extern const th_priorityT th_priority[];
extern const uint8_t isunary[];

#else 

const th_priorityT th_priority[] ={
  [TH_TOK__SEMICOLON]            = TH_PRIORITY__SEMICOLON,
  [TH_TOK__DECLARATION]          = TH_PRIORITY__DECLARATION,

  [TH_TOK__COMMA]                = TH_PRIORITY__COMMA,

  [TH_TOK__TYPEIS]               = TH_PRIORITY__TYPEIS,
  [TH_TOK__TYPEISNT]             = TH_PRIORITY__TYPEIS,
  [TH_TOK__ISTYPE]               = TH_PRIORITY__TYPEIS,

  [TH_TOK__ASSIGNMENT]           = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_STAR]          = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_SLASH]         = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_PERCENT]       = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_PLUS]          = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_MINUS]         = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_AMPERSAND]     = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_CARAT]         = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_BAR]           = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_SHL]           = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_SHR]           = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_ROL]           = TH_PRIORITY__ASSIGNMENT,
  [TH_TOK__ASSIGN_ROR]           = TH_PRIORITY__ASSIGNMENT,

  [TH_TOK__IF]                   = TH_PRIORITY__IF,
  [TH_TOK__ELSE]                 = TH_PRIORITY__IF,
  [TH_TOK__COLON]                = TH_PRIORITY__IF,
  [TH_TOK__QUESTION]             = TH_PRIORITY__IF,

  [TH_TOK__ORL]                  = TH_PRIORITY__LOGICAL_OR,
  [TH_TOK__XORL]                 = TH_PRIORITY__LOGICAL_XOR,
  [TH_TOK__ANDL]                 = TH_PRIORITY__LOGICAL_AND,

  [TH_TOK__BAR]                  = TH_PRIORITY__BITWISE_OR,
  [TH_TOK__CARAT]                = TH_PRIORITY__BITWISE_XOR,
  [TH_TOK__AMPERSAND]            = TH_PRIORITY__BITWISE_AND,
  
  [TH_TOK__EQ]                   = TH_PRIORITY__EQUALITY,
  [TH_TOK__NEQ]                  = TH_PRIORITY__EQUALITY,

  [TH_TOK__OPENED_ANGLE_BRACKET] = TH_PRIORITY__RELATIONS,
  [TH_TOK__CLOSED_ANGLE_BRACKET] = TH_PRIORITY__RELATIONS,
  [TH_TOK__GTEQ]                 = TH_PRIORITY__RELATIONS,
  [TH_TOK__LTEQ]                 = TH_PRIORITY__RELATIONS,

  [TH_TOK__SHL]                  = TH_PRIORITY__SHIFTS,
  [TH_TOK__SHR]                  = TH_PRIORITY__SHIFTS,
  [TH_TOK__ROL]                  = TH_PRIORITY__SHIFTS,
  [TH_TOK__ROR]                  = TH_PRIORITY__SHIFTS,

  [TH_TOK__PLUS]                 = TH_PRIORITY__SIMPLE_ARITH,
  [TH_TOK__MINUS]                = TH_PRIORITY__SIMPLE_ARITH,

  [TH_TOK__STAR]                 = TH_PRIORITY__COMPLEX_ARITH,
  [TH_TOK__SLASH]                = TH_PRIORITY__COMPLEX_ARITH,
  [TH_TOK__PERCENT]              = TH_PRIORITY__COMPLEX_ARITH,

  [TH_TOK__UNARY_PLUS]           = TH_PRIORITY__2,
  [TH_TOK__UNARY_MINUS]          = TH_PRIORITY__2,
  [TH_TOK__UNARY_STAR]           = TH_PRIORITY__2,
  [TH_TOK__UNARY_AMPERSAND]      = TH_PRIORITY__2,

  [TH_TOK__UNARY_SIZEOF]         = TH_PRIORITY__2,
  [TH_TOK__UNARY_TYPEOF]         = TH_PRIORITY__2,
  [TH_TOK__UNARY_COUNTOF]        = TH_PRIORITY__2,

  [TH_TOK__FUNCALL]              = TH_PRIORITY__1,
};

// hash function, generated with vfasttables version 1.1.0.
static th_tokT th_tok__hash(const char* str, const size_t len){
  if(len > TH_TOK__NONE - 1) return 0;
// associated values generated for hash function.
  const uint8_t associated_values[] = {
    252,243,28,218,83,45,123,230,192,203,1,179,122,99,65,40,
    40,89,29,92,101,67,201,22,215,92,72,199,21,43,147,83,
    113,132,210,197,165,193,143,244,182,55,208,47,81,20,57,204,
    66,7,206,98,230,106,221,172,240,46,134,45,250,94,242,102,
    117,255,80,106,139,110,19,209,143,9,149,23,66,148,2,135,
    36,220,84,232,86,245,56,144,113,255,161,117,19,149,194,188,
    228,16,255,162,70,47,127,56,225,222,173,163,20,101,31,61,
    32,39,105,42,158,35,28,148,206,148,13,37,171,215,24,6
  };
  const size_t indices[] = {
    5, 0
  };
  uint8_t hash = associated_values[len];
  for(size_t i = 0; i < sizeof(indices)/sizeof(*indices); i++)
    hash += associated_values[str[indices[i] % len]];

  hash %= TH_TOK__NONE;
  return hash;
}

static th_tokT th_tok__search(const char* const restrict str, const size_t len){
  const th_tokT index = th_tok__hash(str, len);
  const char* table[TH_TOK__NONE] = {
    [TH_TOK__STAR] = "*",
    [TH_TOK__GTEQ] = ">=",
    [TH_TOK__ASSIGN_SLASH] = "/=",
    [TH_TOK__CLOSED_ANGLE_BRACKET] = "<",
    [TH_TOK__ASSIGN_PERCENT] = "%=",
    [TH_TOK__CLOSED_ROUND_BRACKET] = ")",
    [TH_TOK__LTEQ] = "<=",
    [TH_TOK__ASSIGN_ROL] = "<<<=",
    [TH_TOK__ASSIGN_AMPERSAND] = "&=",
    [TH_TOK__ROR] = ">>>",
    [TH_TOK__ASSIGN_ROR] = ">>>=",
    [TH_TOK__PERCENT] = "%",
    [TH_TOK__CLOSED_SQUARE_BRACKET] = "]",
    [TH_TOK__SIZEOF] = "sizeof",
    [TH_TOK__OPENED_ANGLE_BRACKET] = ">",
    [TH_TOK__QUOTE] = "'",
    [TH_TOK__ASSIGN_STAR] = "*=",
    [TH_TOK__CARAT] = "^",
    [TH_TOK__ASSIGN_BAR] = "|=",
    [TH_TOK__COUNTOF] = "countof",
    [TH_TOK__BACKSLASH] = "\\",
    [TH_TOK__XORL] = "^^",
    [TH_TOK__EXISTS] = "exists",
    [TH_TOK__ASSIGN_PLUS] = "+=",
    [TH_TOK__PREPROCESSOR] = "#",
    [TH_TOK__ROL] = "<<<",
    [TH_TOK__TYPEOF] = "typeof",
    [TH_TOK__CONTINUE] = "continue",
    [TH_TOK__BREAK] = "break",
    [TH_TOK__EQ] = "==",
    [TH_TOK__REFL] = "refl",
    [TH_TOK__OPENED_CURLY_BRACKET] = "{",
    [TH_TOK__ORL] = "||",
    [TH_TOK__PLUS] = "+",
    [TH_TOK__ELSE] = "else",
    [TH_TOK__SWITCH] = "switch",
    [TH_TOK__UNARY_INCREMENT] = "++",
    [TH_TOK__OPENED_SINGLE_LINE_COMMENT] = "//",
    [TH_TOK__COMMA] = ",",
    [TH_TOK__ARROW] = "->",
    [TH_TOK__UNARY_DECREMENT] = "--",
    [TH_TOK__CLOSED_CURLY_BRACKET] = "}",
    [TH_TOK__DOUBLE_QUOTE] = "\"",
    [TH_TOK__ERROR] = "@error",
    [TH_TOK__DO] = "do",
    [TH_TOK__TYPEIS] = "::",
    [TH_TOK__BAR] = "|",
    [TH_TOK__DEFAULT] = "default",
    [TH_TOK__SLASH] = "/",
    [TH_TOK__AMPERSAND] = "&",
    [TH_TOK__OPENED_SQUARE_BRACKET] = "[",
    [TH_TOK__RETURN] = "return",
    [TH_TOK__SHR] = "<<",
    [TH_TOK__PERIOD] = ".",
    [TH_TOK__OPENED_MULTI_LINE_COMMENT] = "/*",
    [TH_TOK__TILDE] = "~",
    [TH_TOK__CASE] = "case",
    [TH_TOK__ASSIGN_SHR] = ">>=",
    [TH_TOK__ASSIGNMENT] = "=",
    [TH_TOK__ASSIGN_SHL] = "<<=",
    [TH_TOK__FOR] = "for",
    [TH_TOK__INCLUDE] = "include",
    [TH_TOK__COLON] = ":",
    [TH_TOK__NEQ] = "!=",
    [TH_TOK__DEFER] = "defer",
    [TH_TOK__WHILE] = "while",
    [TH_TOK__ASSIGN_CARAT] = "^=",
    [TH_TOK__SORRY] = "@sorry",
    [TH_TOK__SHL] = ">>",
    [TH_TOK__EXCLAMATION] = "!",
    [TH_TOK__MINUS] = "-",
    [TH_TOK__QUESTION] = "?",
    [TH_TOK__ANDL] = "&&",
    [TH_TOK__SEMICOLON] = ";",
    [TH_TOK__IF] = "if",
    [TH_TOK__OPENED_ROUND_BRACKET] = "(",
    [TH_TOK__TYPEDEF] = "typedef",
    [TH_TOK__ASSIGN_MINUS] = "-=",
    [TH_TOK__UNRESOLVABLE] = "@unresolvable",
    [TH_TOK__TYPEISNT] = "!:",
    [TH_TOK__ISTYPE] = "?:"
  };
  return table[index] && strncmp(table[index], str, len) == 0? index: TH_TOK__NONE;
}

static size_t th_tok__oplen(const char* const restrict str){
  return strspn(str, "+-*/%:;?&|^~!~=><()[]{},.\\#");
}

// find position of terminator.
// if preceeded by '\', find next.
static size_t th_tok__strlen(const char* const restrict base, const char terminator){
  const char* off = base + 1;                         // to skip initial character.
  while(1){
    const char* const term = strchr(off, terminator);
    if(!term) return strlen(base);
    if(off[-1] != '\\') return off - base;
    else off = term + 1;
  }
}

// supports binary. hex. octal & fp encoding.
// all of these share that the starting digit is 0 through 9.
static size_t th_tok__numlen(const char* const restrict str){
// first char is digit?
//  y -> strspn.
//  n -> first char is - or .?
//      y -> second char is . or digit?
//          y -> strspn.
//          n -> return 0.
//      n -> return 0.
// this can still pass values like '..0', which is wrong.
  #define CHARACTER_IS_DIGIT(c) ((unsigned char)(c) - '0' <= 9)
  if(CHARACTER_IS_DIGIT(str[0])) 
    return strspn(str, "0123456789ABCDEFIOXabcdefiox.");
  if(str[0] != '-' && str[0] != '.') return 0;
  if(!CHARACTER_IS_DIGIT(str[1]) && str[1] != '.') return 0;
  return 1 + strspn(str + 1, "0123456789ABCDEFIOXabcdefiox.");
  #undef CHARACTER_IS_DIGIT
}

static size_t th_tok__codelen(const char* const restrict str){
  const char sp_first = str[0] & ~0x20;
  if(
    'A' <= sp_first && 'Z' >= sp_first ||
    str[0] == '_' ||
    str[0] == '$'
  )
    return strspn(str, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_$@");
  else return 0;
}

static th_tokT th_tok__gettok(const char* const restrict str, const size_t len){
  const th_tokT tok = th_tok__search(str, len);
  if(tok == TH_TOK__NONE)
    return TH_TOK__NAME;
  return tok;
}

static th_tokT th_tok__gettok_op(const char* const restrict str, size_t* const restrict len){
  th_tokT tok;
  while((tok = th_tok__search(str, *len)) == TH_TOK__NONE && *len != 0)
    *len -= 1;
  return tok;
}

// full parsing function, returns token & length of token.
// one just has to call this & the token is returned.
// str ~ null-terminated string holding code.
// len ~ length of section of text to tokenise; must not contain any whitespaces.
// may return 'th_TOK__SPECIAL_IMPOSSIBILITY', which has to be handled by the underlying machine.
th_tokT th_tok(const char* const restrict str, size_t* const restrict len){
  if(str[0] == '\n'){ *len = 1; return TH_TOK__NEWLINE; }

  const bool iswhitespace = strchr(" \t\v\r\f", str[0]);
  if(iswhitespace){ *len = strspn(str, " \t\v\r\f"); return TH_TOK__WHITESPACE; }
  if(str[0] == '\''){ *len = th_tok__strlen(str + 1, '\'') + 1; return TH_TOK__CHAR; }
  if(str[0] == '\"'){ *len = th_tok__strlen(str + 1, '\"') + 1; return TH_TOK__STRING; }

  *len = th_tok__numlen(str);
  if(*len) return TH_TOK__VALUE;

  *len = th_tok__codelen(str);
  if(*len) return th_tok__gettok(str, *len);

  *len = th_tok__oplen(str);
  if(*len)
    return th_tok__gettok_op(str, len);
// technically nothing should be able to get here.
  *len = 1;                   // we have to do this or else no program gets compiled.
  return TH_TOK__SPECIAL_IMPOSSIBILITY;
}

#endif
#endif
