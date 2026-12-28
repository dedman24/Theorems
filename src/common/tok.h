#ifndef TH_COMMON_TOK_H_INCLUDED
#define TH_COMMON_TOK_H_INCLUDED

#include "fposT.h"        // fposT.

// stdlib includes.
#include "stddef.h"       // size_t, NULL.
#include "stdint.h"       // integer types.
#include "string.h"       // strncmp.

// names hold the scope lvl within them.
#if UINTPTR_MAX <= UINT32_MAX
typedef uint64_t th_nameT;
#else
typedef uintptr_t th_nameT;
#endif

static uint32_t th_name_extract_id(const th_nameT lvl){
  return lvl & UINT32_MAX;
}

static uint32_t th_name_extract_scope(const th_nameT lvl){
  return lvl >> 32;
}

typedef enum{
  TH_TOK__STRUCT = 97,
  TH_TOK__EXISTS = 88,
  TH_TOK__DEFER = 15,
  TH_TOK__CONTINUE = 103,
  TH_TOK__UNARY_INCREMENT = 58,
  TH_TOK__PRIVATE = 104,
  TH_TOK__SIZEOF = 92,
  TH_TOK__MINUS = 115,
  TH_TOK__SHR = 64,
  TH_TOK__DO = 78,
  TH_TOK__RETURN = 81,
  TH_TOK__CARAT = 65,
  TH_TOK__OPENED_CURLY_BRACKET = 67,
  TH_TOK__ASSIGN_SHR = 118,
  TH_TOK__OPENED_SINGLE_LINE_COMMENT = 122,
  TH_TOK__ASSIGN_CARAT = 119,
  TH_TOK__DOT = 123,
  TH_TOK__ASSIGN_AMPERSAND = 124,
  TH_TOK__DOUBLE_QUOTE = 125,
  TH_TOK__OPENED_ANGLE_BRACKET = 127,
  TH_TOK__ASSIGN_MINUS = 16,
  TH_TOK__ARROW = 4,
  TH_TOK__TYPEOF = 82,
  TH_TOK__TO = 93,
  TH_TOK__FOR = 18,
  TH_TOK__ASSIGN_SHL = 17,
  TH_TOK__IF = 72,
  TH_TOK__ASSIGN_PERCENT = 40,
  TH_TOK__CLOSED_SQUARE_BRACKET = 83,
  TH_TOK__GTEQ = 22,
  TH_TOK__TILDE = 41,
  TH_TOK__UNARY_DECREMENT = 126,
  TH_TOK__PLUS = 47,
  TH_TOK__XORL = 76,
  TH_TOK__ASSIGNMENT = 23,
  TH_TOK__EXCLAMATION = 63,
  TH_TOK__CLOSED_ROUND_BRACKET = 69,
  TH_TOK__ASSIGN_PLUS = 110,
  TH_TOK__NEQ = 54,
  TH_TOK__LTEQ = 49,
  TH_TOK__LAMBDA = 1,
  TH_TOK__ENUM = 101,
  TH_TOK__ASSIGN_STAR = 100,
  TH_TOK__COLON = 51,
  TH_TOK__CLOSED_ANGLE_BRACKET = 53,
  TH_TOK__COUNTOF = 77,
  TH_TOK__ANDL = 86,
  TH_TOK__WHILE = 71,
  TH_TOK__BAR = 9,
  TH_TOK__QUOTE = 11,
  TH_TOK__ELSE = 26,
  TH_TOK__ASSIGN_ROL = 79,
  TH_TOK__ORL = 20,
  TH_TOK__BACKSLASH = 5,
  TH_TOK__STAR = 27,
  TH_TOK__CONST = 33,
  TH_TOK__ROL = 32,
  TH_TOK__ROR = 106,
  TH_TOK__MATCH = 7,
  TH_TOK__OPENED_SQUARE_BRACKET = 13,
  TH_TOK__BREAK = 19,
  TH_TOK__ASSIGN_SLASH = 14,
  TH_TOK__PERCENT = 35,
  TH_TOK__OPENED_ROUND_BRACKET = 109,
  TH_TOK__EQTYPE = 2,
  TH_TOK__POW = 38,
  TH_TOK__QUESTION = 73,
  TH_TOK__SUBTYPE = 114,
  TH_TOK__SLASH = 111,
  TH_TOK__CLOSED_CURLY_BRACKET = 89,
  TH_TOK__INCLUDE = 52,
  TH_TOK__AMPERSAND = 75,
  TH_TOK__EQ = 34,
  TH_TOK__ASSIGN_BAR = 91,
  TH_TOK__DOTDOT = 6,
  TH_TOK__LET = 116,
  TH_TOK__OPENED_MULTI_LINE_COMMENT = 80,
  TH_TOK__SHL = 10,
  TH_TOK__SEMICOLON = 99,
  TH_TOK__COMMA = 85,
  TH_TOK__ASSIGN_ROR = 25,
  TH_TOK__OPERATOR = 107,
  TH_TOK__NONE = 128,

  TH_TOK__UNARY_PLUS,
  TH_TOK__UNARY_MINUS,
  TH_TOK__UNARY_STAR,
  TH_TOK__UNARY_AMPERSAND,
  TH_TOK__UNARY_SIZEOF,
  TH_TOK__UNARY_TYPEOF,
  TH_TOK__UNARY_COUNTOF,
  TH_TOK__FUNCALL,

  TH_TOK__DECLARATION,
  TH_TOK__NAME,
  TH_TOK__VALUE,
  TH_TOK__CHAR,
  TH_TOK__STRING,

  TH_TOK__SPECIAL_IMPOSSIBILITY,
  TH_TOK__WHITESPACE,
  TH_TOK__NEWLINE
} th_tokT;

#define TH_TOK__BINARY_OPS_CNT TH_TOK__NONE
#define TH_TOK__UNARY_OPS_CNT (TH_TOK__FUNCALL - TH_TOK__UNARY_PLUS + 1)
#define TH_TOK__UNARY_START TH_TOK__UNARY_PLUS
#define TH_TOK__UNARY_END   TH_TOK__FUNCALL

th_tokT th_tok(const char* const restrict str, size_t* const restrict len);

// NOTE: how do we handle certain C ops having different associativity directions (L->R vs R->L)?
typedef enum{
  TH_PRIORITY__LOWEST,                                     //
  TH_PRIORITY__SEMICOLON,                                  // ';'.
  TH_PRIORITY__DECLARATION,                                // variable declarations.
  TH_PRIORITY__COLON,                                      // ':'.
  TH_PRIORITY__COMMA,                                      // ','.
  TH_PRIORITY__ARROW,                                      // '->', 'to'.
  TH_PRIORITY__EQTYPE,                                     // '==='.
  TH_PRIORITY__ASSIGNMENT,                                 // '='.
  TH_PRIORITY__IF,                                         // 'if'.
  TH_PRIORITY__LOGICAL,                                    // '&&', '||', '^^'.
  TH_PRIORITY__EQUALITY,                                   // '==', '!=', '>', '>=', '<', '<='.
  TH_PRIORITY__BITWISE,                                    // '&', '|', '^'.
  TH_PRIORITY__SHIFTS,                                     // '<<', '>>', '<<<', '>>>'.
  TH_PRIORITY__SIMPLE_ARITH,                               // '+', binary '-'.
  TH_PRIORITY__COMPLEX_ARITH,                              // '*', '/', '%'.
  TH_PRIORITY__UNARY,                                      // many unary ops.
  TH_PRIORITY__DEPENDENT_TYPES,                            // 'for', 'exists'.
  TH_PRIORITY__FUNCALL,                                    // function calls.
  TH_PRIORITY__HIGHEST                                     // highest priority level not assigned to operation; think of this as being round brackets.
} th_priorityT;

bool th_tok_priority(const th_tokT prev, const th_tokT ours);

#ifndef TH_IMPLEMENTATION
extern const char* th_tok_strings[TH_TOK__NONE];
#else

static const th_priorityT th_priority[] ={
  [TH_TOK__SEMICOLON]            = TH_PRIORITY__SEMICOLON,
  [TH_TOK__DECLARATION]          = TH_PRIORITY__DECLARATION,

  [TH_TOK__COLON]                = TH_PRIORITY__COLON,

  [TH_TOK__COMMA]                = TH_PRIORITY__COMMA,
  [TH_TOK__TO]                   = TH_PRIORITY__ARROW,
  [TH_TOK__ARROW]                = TH_PRIORITY__ARROW,
  [TH_TOK__EQTYPE]               = TH_PRIORITY__EQTYPE,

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

  [TH_TOK__ORL]                  = TH_PRIORITY__LOGICAL,
  [TH_TOK__XORL]                 = TH_PRIORITY__LOGICAL,
  [TH_TOK__ANDL]                 = TH_PRIORITY__LOGICAL,
  
  [TH_TOK__EQ]                   = TH_PRIORITY__EQUALITY,
  [TH_TOK__NEQ]                  = TH_PRIORITY__EQUALITY,

  [TH_TOK__OPENED_ANGLE_BRACKET] = TH_PRIORITY__EQUALITY,
  [TH_TOK__CLOSED_ANGLE_BRACKET] = TH_PRIORITY__EQUALITY,
  [TH_TOK__GTEQ]                 = TH_PRIORITY__EQUALITY,
  [TH_TOK__LTEQ]                 = TH_PRIORITY__EQUALITY,

  [TH_TOK__BAR]                  = TH_PRIORITY__BITWISE,
  [TH_TOK__CARAT]                = TH_PRIORITY__BITWISE,
  [TH_TOK__AMPERSAND]            = TH_PRIORITY__BITWISE,

  [TH_TOK__SHL]                  = TH_PRIORITY__SHIFTS,
  [TH_TOK__SHR]                  = TH_PRIORITY__SHIFTS,
  [TH_TOK__ROL]                  = TH_PRIORITY__SHIFTS,
  [TH_TOK__ROR]                  = TH_PRIORITY__SHIFTS,

  [TH_TOK__PLUS]                 = TH_PRIORITY__SIMPLE_ARITH,
  [TH_TOK__MINUS]                = TH_PRIORITY__SIMPLE_ARITH,

  [TH_TOK__STAR]                 = TH_PRIORITY__COMPLEX_ARITH,
  [TH_TOK__SLASH]                = TH_PRIORITY__COMPLEX_ARITH,
  [TH_TOK__PERCENT]              = TH_PRIORITY__COMPLEX_ARITH,

  [TH_TOK__UNARY_PLUS]           = TH_PRIORITY__UNARY,
  [TH_TOK__UNARY_MINUS]          = TH_PRIORITY__UNARY,
  [TH_TOK__UNARY_STAR]           = TH_PRIORITY__UNARY,
  [TH_TOK__UNARY_AMPERSAND]      = TH_PRIORITY__UNARY,

  [TH_TOK__UNARY_SIZEOF]         = TH_PRIORITY__UNARY,
  [TH_TOK__UNARY_TYPEOF]         = TH_PRIORITY__UNARY,
  [TH_TOK__UNARY_COUNTOF]        = TH_PRIORITY__UNARY,

  [TH_TOK__FOR]                  = TH_PRIORITY__DEPENDENT_TYPES,
  [TH_TOK__EXISTS]               = TH_PRIORITY__DEPENDENT_TYPES,

  [TH_TOK__FUNCALL]              = TH_PRIORITY__FUNCALL,
};

// returns 'true' if:
//  'ours' is l-assoc && prio(prev) <  prio(ours) ||
//  'ours' is r-assoc && prio(prev) <= prio(ours).
bool th_tok_priority(const th_tokT prev, const th_tokT ours){
  #define shl_mod8(x) (1 << (x) % 8)
// NOTE: has to be changed each time some new token is added. be _very_ conservative in what you add!
// all elements here are left associative.
  const uint8_t assoiativity[16] = {
    [5]  = shl_mod8(TH_TOK__PLUS),
    [14] = shl_mod8(TH_TOK__MINUS)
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
    136,49,60,28,203,91,5,178,74,98,228,6,117,180,36,12,
    120,183,238,234,179,68,93,167,242,204,58,83,209,130,54,222,
    56,199,102,63,130,57,141,45,94,74,245,255,210,161,165,31,
    196,198,48,34,18,135,24,197,31,243,193,25,66,51,167,204,
    177,122,34,189,77,120,187,30,136,1,167,76,196,86,241,199,
    156,132,153,15,20,80,130,18,198,62,106,174,234,17,8,0,
    57,77,156,35,154,160,36,222,247,232,51,20,47,150,250,248,
    13,32,82,51,169,128,166,182,49,244,46,73,236,84,60,26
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

const char* th_tok_strings[TH_TOK__NONE] = {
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
  [TH_TOK__CONTINUE] = "continue",
  [TH_TOK__EQTYPE] = "===",
  [TH_TOK__OPERATOR] = "operator",
  [TH_TOK__PRIVATE] = "private"
};

static th_tokT th_tok__search(const char* const restrict str, const size_t len){
  const th_tokT index = th_tok__hash(str, len);
  return th_tok_strings[index] && strncmp(th_tok_strings[index], str, len) == 0? index: TH_TOK__NONE;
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
