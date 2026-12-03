#ifndef TH_COMMON_TOK_H_INCLUDED
#define TH_COMMON_TOK_H_INCLUDED

#include "fposT.h"        // fposT.

// stdlib includes.
#include "stddef.h"       // size_t, NULL.
#include "stdint.h"       // integer types.
#include "string.h"       // strncmp.

typedef uintptr_t th_nameT;

typedef enum{
  TH_TOK__BAR = 39,
  TH_TOK__CLOSED_ANGLE_BRACKET = 49,
  TH_TOK__QUESTION = 51,
  TH_TOK__TILDE = 53,
  TH_TOK__COMMA = 55,
  TH_TOK__CLOSED_CURLY_BRACKET = 57,
  TH_TOK__LET = 78,
  TH_TOK__LTEQ = 50,
  TH_TOK__SLASH = 79,
  TH_TOK__CLOSED_ROUND_BRACKET = 81,
  TH_TOK__NEQ = 61,
  TH_TOK__PERIOD = 83,
  TH_TOK__OPENED_ROUND_BRACKET = 85,
  TH_TOK__PERCENT = 99,
  TH_TOK__BACKSLASH = 101,
  TH_TOK__SEMICOLON = 103,
  TH_TOK__ASSIGN_STAR = 93,
  TH_TOK__SHL = 0,
  TH_TOK__ASSIGN_CARAT = 124,
  TH_TOK__OPENED_ANGLE_BRACKET = 87,
  TH_TOK__PLUS = 127,
  TH_TOK__GTEQ = 5,
  TH_TOK__FOR = 68,
  TH_TOK__REFL = 6,
  TH_TOK__CARAT = 69,
  TH_TOK__ASSIGN_SHR = 116,
  TH_TOK__COUNTOF = 63,
  TH_TOK__WHILE = 8,
  TH_TOK__EQ = 10,
  TH_TOK__RETURN = 9,
  TH_TOK__IF = 70,
  TH_TOK__UNARY_DECREMENT = 26,
  TH_TOK__ASSIGN_PERCENT = 11,
  TH_TOK__ROL = 73,
  TH_TOK__ASSIGN_SLASH = 65,
  TH_TOK__DEFER = 72,
  TH_TOK__ASSIGNMENT = 97,
  TH_TOK__ARROW = 13,
  TH_TOK__SUBTYPE = 67,
  TH_TOK__STAR = 7,
  TH_TOK__ASSIGN_MINUS = 18,
  TH_TOK__EXISTS = 106,
  TH_TOK__OPENED_MULTI_LINE_COMMENT = 20,
  TH_TOK__BREAK = 74,
  TH_TOK__DOUBLE_QUOTE = 15,
  TH_TOK__OPENED_CURLY_BRACKET = 17,
  TH_TOK__DO = 14,
  TH_TOK__ERROR = 16,
  TH_TOK__ASSIGN_AMPERSAND = 107,
  TH_TOK__EXCLAMATION = 71,
  TH_TOK__UNARY_INCREMENT = 40,
  TH_TOK__INCLUDE = 100,
  TH_TOK__POW = 48,
  TH_TOK__MATCH = 66,
  TH_TOK__CLOSED_SQUARE_BRACKET = 19,
  TH_TOK__SHR = 90,
  TH_TOK__ROR = 111,
  TH_TOK__ASSIGN_PLUS = 25,
  TH_TOK__ASSIGN_ROR = 60,
  TH_TOK__OPENED_SQUARE_BRACKET = 41,
  TH_TOK__ORL = 80,
  TH_TOK__ASSIGN_ROL = 22,
  TH_TOK__OPENED_SINGLE_LINE_COMMENT = 120,
  TH_TOK__COLON = 3,
  TH_TOK__XORL = 110,
  TH_TOK__ASSIGN_BAR = 109,
  TH_TOK__ASSIGN_SHL = 33,
  TH_TOK__ANDL = 76,
  TH_TOK__SORRY = 1,
  TH_TOK__SIZEOF = 117,
  TH_TOK__AMPERSAND = 35,
  TH_TOK__QUOTE = 21,
  TH_TOK__TYPEOF = 102,
  TH_TOK__UNRESOLVABLE = 62,
  TH_TOK__MINUS = 113,
  TH_TOK__CONTINUE = 2,
  TH_TOK__ELSE = 54,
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
  TH_PRIORITY__COLON,                                      // '::'.
  TH_PRIORITY__ASSIGNMENT,                                 // '='.
  TH_PRIORITY__IF,                                         // 'if', ternary if.
  TH_PRIORITY__LOGICAL_OR,                                 // '||'.
  TH_PRIORITY__LOGICAL_XOR,                                // '^^'.
  TH_PRIORITY__LOGICAL_AND,                                // '&&'.
  TH_PRIORITY__EQUALITY,                                   // '==', '!='.
  TH_PRIORITY__RELATIONS,                                  // '>', '>=', '<', '<='.
  TH_PRIORITY__BITWISE_OR,                                 // '|'.
  TH_PRIORITY__BITWISE_XOR,                                // '^'.
  TH_PRIORITY__BITWISE_AND,                                // '&'.
  TH_PRIORITY__SHIFTS,                                     // '<<', '>>', '<<<', '>>>'.
  TH_PRIORITY__SIMPLE_ARITH,                               // '+', binary '-'.
  TH_PRIORITY__COMPLEX_ARITH,                              // '*', '/', '%'.
  TH_PRIORITY__2,                                          // second highest priority level.
  TH_PRIORITY__1,                                          // highest priority level.
  TH_PRIORITY__HIGHEST                                     // highest priority level not assigned to operation; this and __LOWEST mght be useful.
} th_priorityT;

bool th_tok_priority(const th_tokT prev, const th_tokT ours);

#ifdef TH_IMPLEMENTATION

static const th_priorityT th_priority[] ={
  [TH_TOK__SEMICOLON]            = TH_PRIORITY__SEMICOLON,
  [TH_TOK__DECLARATION]          = TH_PRIORITY__DECLARATION,

  [TH_TOK__COMMA]                = TH_PRIORITY__COMMA,

  [TH_TOK__COLON]                = TH_PRIORITY__COLON,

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
  
  [TH_TOK__EQ]                   = TH_PRIORITY__EQUALITY,
  [TH_TOK__NEQ]                  = TH_PRIORITY__EQUALITY,

  [TH_TOK__OPENED_ANGLE_BRACKET] = TH_PRIORITY__RELATIONS,
  [TH_TOK__CLOSED_ANGLE_BRACKET] = TH_PRIORITY__RELATIONS,
  [TH_TOK__GTEQ]                 = TH_PRIORITY__RELATIONS,
  [TH_TOK__LTEQ]                 = TH_PRIORITY__RELATIONS,

  [TH_TOK__BAR]                  = TH_PRIORITY__BITWISE_OR,
  [TH_TOK__CARAT]                = TH_PRIORITY__BITWISE_XOR,
  [TH_TOK__AMPERSAND]            = TH_PRIORITY__BITWISE_AND,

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

// returns 'true' if:
//  'ours' is l-assoc && prio(prev) <  prio(ours) ||
//  'ours' is r-assoc && prio(prev) <= prio(ours).
bool th_tok_priority(const th_tokT prev, const th_tokT ours){
  #define shl_mod8(x) (1 << (x) % 8)
// NOTE: has to be changed each time some new token is added. be _very_ conservative in what you add!  
  const uint8_t assoiativity[16] = {
    [14] = shl_mod8(TH_TOK__MINUS),
    [15] = shl_mod8(TH_TOK__PLUS)
  };

  if(assoiativity[ours/8] >> ours%8 & 1)
    return th_priority[prev] <  th_priority[ours];
  else
    return th_priority[prev] <= th_priority[ours];
  #undef shl_mod8
}

// hash function, generated with vfasttables version 1.1.0.
static th_tokT th_tok__hash(const char* str, const size_t len){
  if(len > TH_TOK__NONE - 1) return 0;
// associated values generated for hash function.
  const uint8_t associated_values[] = {
    152,55,96,207,156,36,14,171,197,253,58,101,23,202,252,14,
    163,25,184,146,106,96,196,72,6,97,26,121,174,204,210,168,
    228,72,172,183,207,150,246,175,207,205,104,36,64,157,206,76,
    76,56,224,250,254,174,183,60,154,131,166,216,189,149,16,62,
    76,241,94,50,143,205,169,158,68,70,232,70,34,39,2,39,
    66,106,106,94,75,114,238,248,23,117,132,57,23,174,7,156,
    39,180,211,248,146,180,191,97,248,39,21,86,102,143,197,28,
    169,210,182,168,25,154,195,114,39,167,31,109,120,129,191,22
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
    [TH_TOK__QUOTE] = "'",
    [TH_TOK__OPENED_CURLY_BRACKET] = "{",
    [TH_TOK__FOR] = "for",
    [TH_TOK__MATCH] = "match",
    [TH_TOK__ASSIGN_AMPERSAND] = "&=",
    [TH_TOK__ASSIGNMENT] = "=",
    [TH_TOK__CLOSED_SQUARE_BRACKET] = "]",
    [TH_TOK__COMMA] = ",",
    [TH_TOK__RETURN] = "return",
    [TH_TOK__SHL] = ">>",
    [TH_TOK__PERIOD] = ".",
    [TH_TOK__MINUS] = "-",
    [TH_TOK__OPENED_SINGLE_LINE_COMMENT] = "//",
    [TH_TOK__OPENED_ANGLE_BRACKET] = ">",
    [TH_TOK__XORL] = "^^",
    [TH_TOK__ASSIGN_PLUS] = "+=",
    [TH_TOK__EXISTS] = "exists",
    [TH_TOK__ASSIGN_STAR] = "*=",
    [TH_TOK__ELSE] = "else",
    [TH_TOK__CONTINUE] = "continue",
    [TH_TOK__CLOSED_ANGLE_BRACKET] = "<",
    [TH_TOK__COLON] = ":",
    [TH_TOK__ASSIGN_CARAT] = "^=",
    [TH_TOK__AMPERSAND] = "&",
    [TH_TOK__CLOSED_ROUND_BRACKET] = ")",
    [TH_TOK__LET] = "let",
    [TH_TOK__ASSIGN_MINUS] = "-=",
    [TH_TOK__ASSIGN_SLASH] = "/=",
    [TH_TOK__EQ] = "==",
    [TH_TOK__ASSIGN_SHL] = "<<=",
    [TH_TOK__SORRY] = "@sorry",
    [TH_TOK__OPENED_SQUARE_BRACKET] = "[",
    [TH_TOK__WHILE] = "while",
    [TH_TOK__SHR] = "<<",
    [TH_TOK__SEMICOLON] = ";",
    [TH_TOK__ARROW] = "->",
    [TH_TOK__SLASH] = "/",
    [TH_TOK__LTEQ] = "<=",
    [TH_TOK__OPENED_ROUND_BRACKET] = "(",
    [TH_TOK__ASSIGN_BAR] = "|=",
    [TH_TOK__CARAT] = "^",
    [TH_TOK__TYPEOF] = "typeof",
    [TH_TOK__UNARY_DECREMENT] = "--",
    [TH_TOK__NEQ] = "!=",
    [TH_TOK__ORL] = "||",
    [TH_TOK__INCLUDE] = "include",
    [TH_TOK__QUESTION] = "?",
    [TH_TOK__REFL] = "refl",
    [TH_TOK__GTEQ] = ">=",
    [TH_TOK__OPENED_MULTI_LINE_COMMENT] = "/*",
    [TH_TOK__PLUS] = "+",
    [TH_TOK__ASSIGN_PERCENT] = "%=",
    [TH_TOK__TILDE] = "~",
    [TH_TOK__ASSIGN_ROL] = "<<<=",
    [TH_TOK__DO] = "do",
    [TH_TOK__UNARY_INCREMENT] = "++",
    [TH_TOK__ASSIGN_SHR] = ">>=",
    [TH_TOK__ROL] = "<<<",
    [TH_TOK__BACKSLASH] = "\\",
    [TH_TOK__UNRESOLVABLE] = "@unresolvable",
    [TH_TOK__IF] = "if",
    [TH_TOK__ROR] = ">>>",
    [TH_TOK__BREAK] = "break",
    [TH_TOK__ANDL] = "&&",
    [TH_TOK__STAR] = "*",
    [TH_TOK__ERROR] = "@error",
    [TH_TOK__DEFER] = "defer",
    [TH_TOK__ASSIGN_ROR] = ">>>=",
    [TH_TOK__COUNTOF] = "countof",
    [TH_TOK__SIZEOF] = "sizeof",
    [TH_TOK__EXCLAMATION] = "!",
    [TH_TOK__BAR] = "|",
    [TH_TOK__CLOSED_CURLY_BRACKET] = "}",
    [TH_TOK__PERCENT] = "%",
    [TH_TOK__DOUBLE_QUOTE] = "\"",
    [TH_TOK__POW] = "**",
    [TH_TOK__SUBTYPE] = "<:"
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
