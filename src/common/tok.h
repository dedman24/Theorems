#ifndef TH_COMMON_TOK_H_INCLUDED
#define TH_COMMON_TOK_H_INCLUDED

#include "fposT.h"        // fposT.

// stdlib includes.
#include "stddef.h"       // size_t, NULL.
#include "stdint.h"       // integer types.
#include "string.h"       // strncmp.

typedef uintptr_t th_nameT;

typedef enum{
  TH_TOK__COLON = 52,
  TH_TOK__MATCH = 22,
  TH_TOK__ASSIGN_SHR = 118,
  TH_TOK__STAR = 120,
  TH_TOK__CARAT = 122,
  TH_TOK__MINUS = 6,
  TH_TOK__ASSIGN_CARAT = 29,
  TH_TOK__EQ = 119,
  TH_TOK__SHR = 3,
  TH_TOK__SLASH = 10,
  TH_TOK__ASSIGN_STAR = 28,
  TH_TOK__ELSE = 121,
  TH_TOK__ASSIGN_PLUS = 8,
  TH_TOK__AMPERSAND = 32,
  TH_TOK__DEFER = 34,
  TH_TOK__CLOSED_SQUARE_BRACKET = 36,
  TH_TOK__CONST = 38,
  TH_TOK__ASSIGN_SLASH = 37,
  TH_TOK__STRUCT = 9,
  TH_TOK__DO = 39,
  TH_TOK__EXCLAMATION = 42,
  TH_TOK__SUBTYPE = 0,
  TH_TOK__CLOSED_ANGLE_BRACKET = 58,
  TH_TOK__PERCENT = 54,
  TH_TOK__CLOSED_ROUND_BRACKET = 60,
  TH_TOK__GTEQ = 24,
  TH_TOK__OPENED_CURLY_BRACKET = 62,
  TH_TOK__POW = 65,
  TH_TOK__DOTDOT = 59,
  TH_TOK__TO = 14,
  TH_TOK__ASSIGN_SHL = 27,
  TH_TOK__ORL = 69,
  TH_TOK__ASSIGN_ROR = 87,
  TH_TOK__OPENED_SQUARE_BRACKET = 64,
  TH_TOK__COMMA = 66,
  TH_TOK__FOR = 11,
  TH_TOK__ANDL = 105,
  TH_TOK__ARROW = 68,
  TH_TOK__IF = 13,
  TH_TOK__LTEQ = 61,
  TH_TOK__BREAK = 70,
  TH_TOK__ROR = 23,
  TH_TOK__WHILE = 56,
  TH_TOK__LAMBDA = 47,
  TH_TOK__TILDE = 72,
  TH_TOK__PLUS = 80,
  TH_TOK__BAR = 124,
  TH_TOK__OPENED_ANGLE_BRACKET = 112,
  TH_TOK__QUESTION = 126,
  TH_TOK__INCLUDE = 82,
  TH_TOK__EXISTS = 90,
  TH_TOK__UNARY_INCREMENT = 25,
  TH_TOK__ROL = 97,
  TH_TOK__LET = 104,
  TH_TOK__ASSIGN_PERCENT = 123,
  TH_TOK__ASSIGN_MINUS = 35,
  TH_TOK__OPENED_MULTI_LINE_COMMENT = 74,
  TH_TOK__NEQ = 53,
  TH_TOK__ASSIGN_AMPERSAND = 48,
  TH_TOK__OPENED_ROUND_BRACKET = 76,
  TH_TOK__TYPEOF = 98,
  TH_TOK__SIZEOF = 43,
  TH_TOK__SHL = 57,
  TH_TOK__QUOTE = 88,
  TH_TOK__ASSIGN_ROL = 33,
  TH_TOK__RETURN = 85,
  TH_TOK__XORL = 67,
  TH_TOK__OPENED_SINGLE_LINE_COMMENT = 83,
  TH_TOK__COUNTOF = 55,
  TH_TOK__SEMICOLON = 26,
  TH_TOK__CLOSED_CURLY_BRACKET = 116,
  TH_TOK__ASSIGNMENT = 46,
  TH_TOK__ENUM = 7,
  TH_TOK__BACKSLASH = 78,
  TH_TOK__ASSIGN_BAR = 30,
  TH_TOK__UNARY_DECREMENT = 79,
  TH_TOK__DOUBLE_QUOTE = 92,
  TH_TOK__DOT = 114,
  TH_TOK__CONTINUE = 1,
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
    [0]  = shl_mod8(TH_TOK__MINUS),
    [10] = shl_mod8(TH_TOK__PLUS)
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
    63,166,111,205,141,24,104,189,253,81,171,75,165,149,208,187,
    57,57,181,18,95,138,168,231,209,88,205,142,234,254,82,205,
    24,130,155,246,211,72,253,25,83,203,233,213,142,240,102,242,
    51,173,150,94,89,161,138,71,56,183,199,250,10,68,101,44,
    219,243,206,73,76,187,24,140,13,201,2,16,83,143,243,16,
    151,244,209,220,17,233,141,181,0,126,192,141,84,255,106,40,
    2,216,215,135,69,125,78,236,46,80,212,22,111,191,125,115,
    78,227,240,245,44,181,231,80,220,123,37,204,235,231,209,177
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
    [TH_TOK__COLON] = ":",
    [TH_TOK__MATCH] = "match",
    [TH_TOK__ASSIGN_SHR] = ">>=",
    [TH_TOK__STAR] = "*",
    [TH_TOK__CARAT] = "^",
    [TH_TOK__MINUS] = "-",
    [TH_TOK__ASSIGN_CARAT] = "^=",
    [TH_TOK__EQ] = "==",
    [TH_TOK__SHR] = "<<",
    [TH_TOK__SLASH] = "/",
    [TH_TOK__ASSIGN_STAR] = "*=",
    [TH_TOK__ELSE] = "else",
    [TH_TOK__ASSIGN_PLUS] = "+=",
    [TH_TOK__AMPERSAND] = "&",
    [TH_TOK__DEFER] = "defer",
    [TH_TOK__CLOSED_SQUARE_BRACKET] = "]",
    [TH_TOK__CONST] = "const",
    [TH_TOK__ASSIGN_SLASH] = "/=",
    [TH_TOK__STRUCT] = "struct",
    [TH_TOK__DO] = "do",
    [TH_TOK__EXCLAMATION] = "!",
    [TH_TOK__SUBTYPE] = "subtype",
    [TH_TOK__CLOSED_ANGLE_BRACKET] = "<",
    [TH_TOK__PERCENT] = "%",
    [TH_TOK__CLOSED_ROUND_BRACKET] = ")",
    [TH_TOK__GTEQ] = ">=",
    [TH_TOK__OPENED_CURLY_BRACKET] = "{",
    [TH_TOK__POW] = "**",
    [TH_TOK__DOTDOT] = "..",
    [TH_TOK__TO] = "to",
    [TH_TOK__ASSIGN_SHL] = "<<=",
    [TH_TOK__ORL] = "||",
    [TH_TOK__ASSIGN_ROR] = ">>>=",
    [TH_TOK__OPENED_SQUARE_BRACKET] = "[",
    [TH_TOK__COMMA] = ",",
    [TH_TOK__FOR] = "for",
    [TH_TOK__ANDL] = "&&",
    [TH_TOK__ARROW] = "->",
    [TH_TOK__IF] = "if",
    [TH_TOK__LTEQ] = "<=",
    [TH_TOK__BREAK] = "break",
    [TH_TOK__ROR] = ">>>",
    [TH_TOK__WHILE] = "while",
    [TH_TOK__LAMBDA] = "lambda",
    [TH_TOK__TILDE] = "~",
    [TH_TOK__PLUS] = "+",
    [TH_TOK__BAR] = "|",
    [TH_TOK__OPENED_ANGLE_BRACKET] = ">",
    [TH_TOK__QUESTION] = "?",
    [TH_TOK__INCLUDE] = "include",
    [TH_TOK__EXISTS] = "exists",
    [TH_TOK__UNARY_INCREMENT] = "++",
    [TH_TOK__ROL] = "<<<",
    [TH_TOK__LET] = "let",
    [TH_TOK__ASSIGN_PERCENT] = "%=",
    [TH_TOK__ASSIGN_MINUS] = "-=",
    [TH_TOK__OPENED_MULTI_LINE_COMMENT] = "/*",
    [TH_TOK__NEQ] = "!=",
    [TH_TOK__ASSIGN_AMPERSAND] = "&=",
    [TH_TOK__OPENED_ROUND_BRACKET] = "(",
    [TH_TOK__TYPEOF] = "typeof",
    [TH_TOK__SIZEOF] = "sizeof",
    [TH_TOK__SHL] = ">>",
    [TH_TOK__QUOTE] = "'",
    [TH_TOK__ASSIGN_ROL] = "<<<=",
    [TH_TOK__RETURN] = "return",
    [TH_TOK__XORL] = "^^",
    [TH_TOK__OPENED_SINGLE_LINE_COMMENT] = "//",
    [TH_TOK__COUNTOF] = "countof",
    [TH_TOK__SEMICOLON] = ";",
    [TH_TOK__CLOSED_CURLY_BRACKET] = "}",
    [TH_TOK__ASSIGNMENT] = "=",
    [TH_TOK__ENUM] = "enum",
    [TH_TOK__BACKSLASH] = "\\",
    [TH_TOK__ASSIGN_BAR] = "|=",
    [TH_TOK__UNARY_DECREMENT] = "--",
    [TH_TOK__DOUBLE_QUOTE] = "\"",
    [TH_TOK__DOT] = ".",
    [TH_TOK__CONTINUE] = "continue"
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
