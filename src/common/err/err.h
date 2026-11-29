#ifndef TH_COMMON_ERR_H_INCLUDED
#define TH_COMMON_ERR_H_INCLUDED

// this library handles errors.

#include "../fposT.h"                   // fpos type.
#include "../linking/rc.h"              // reference-counted strings.
#include "../ansi_colours.h"            // terminal colours.
#include "../linking/vfastarr.h"        // array type & ops.
#include "../../parse/version.h"        // TH_VERSION_STR.
#include "../../interpreter/ast.h"      // abstract syntax tree stuff.
#include "../variables/variables.h"     // types & qualifiers.

// stdlib includes.
#include "stdio.h"                      // puts, printf.
#include "string.h"                     // memory, string handling ops.
#include "stdbool.h"                    // bool.

// enum holding all impossibilities.
// on adding impossibilities:
//  only add them at the end.
//  when removing impossibilities, do not alter values of old impossibilities; error codes should stay consistent across versions.
// running out of impossibilities is impossible (XDDD) because we report them with a u32.
// as long as we don't have more than 2**32 different impossible edge cases, never reuse old codes.
enum{
  TH_IMPOSSIBILITY__PARSE_OPTION             = 0,
  TH_IMPOSSIBILITY__NAME_H_DEFAULT           = 1,
  TH_IMPOSSIBILITY__OP_TYPE                  = 2,
  TH_IMPOSSIBILITY__VARIABLE_TYPE            = 3,
  TH_IMPOSSIBILITY__TOKENISER_STATE_NAME     = 4,
  TH_IMPOSSIBILITY__MISSING_SRC              = 6,
  TH_IMPOSSIBILITY__TYPECHECK_TOP_LVL        = 7,
  TH_IMPOSSIBILITY__TYPECHECK_TOP_LVL2       = 8,
  TH_IMPOSSIBILITY__PROGRAM_NULL             = 9,
};

// lovely way of handling errors, isn't it?
typedef enum{
  TH_ERROR__NONE,
  TH_ERROR__IMPOSSIBILITY,
  TH_ERROR__AST_TOO_FEW_OPERANDS,
  TH_ERROR__EXPECTED_EXPRESSION,
  TH_ERROR__EXPECTED_IDENTIFIER,

  TH_ERROR__CLOSED_ROUND_BRACKET,

  TH_ERROR__IF_WRONG,
  TH_ERROR__IF_ELSE_NO_PREV,
  TH_ERROR__IF_NO_ROUND_BRACKET,
  TH_ERROR__IF_TERNARY_WRONG,
  TH_ERROR__IF_TERNARY_ELSE_NO_PREV,

  TH_ERROR__ASSIGNMENT_CONST,
  TH_ERROR__ASSIGNMENT_RVALUE,
  TH_ERROR__ASSIGNMENT_IMMEDIATE,

  TH_ERROR__DECLARATION_WRONG,
  TH_ERROR__DECLARATION_EXPECTED_ID,
  TH_ERROR__DECLARATION_EXPECTED_EQ,
  TH_ERROR__DECLARATION_REDEFINITION,
  TH_ERROR__DECLARATION_INVALID_TYPE,
  TH_ERROR__DECLARATION_INCOMPATIBLE_TYPE,

  TH_ERROR__TYPEDEF_WRONG,
  TH_ERROR__TYPEDEF_EXPECTED_ID,
  TH_ERROR__TYPEDEF_REDEFINITION,
  TH_ERROR__TYPEDEF_INCOMPLETE_MASTER,

  TH_ERROR__TOKENISER_INVALID_UNARY,
  TH_ERROR__TOKENISER_UNKNOWN_TOKEN,
  TH_ERROR__TOKENISER_ADJACENT_OPERANDS,
  TH_ERROR__TOKENISER_DOUBLE_QUALIFIERS,

  TH_ERROR__INDENTATION_DEPTH_NEGATIVE,
  TH_ERROR__INDENTATION_DEPTH_TOO_HIGH,

  TH_ERROR__VALUE_UNDEFINED,
  TH_ERROR__VALUE_UNASSIGNED,
  TH_ERROR__VALUE_TOO_FEW_BYTES,
  TH_ERROR__VALUE_CHAR_TOO_LONG,
  TH_ERROR__VALUE_CHAR_TOO_SHORT,
  TH_ERROR__VALUE_CHAR_UNFINISHED,
  TH_ERROR__VALUE_STRING_UNFINISHED,
  TH_ERROR__VALUE_FORMAT_UNKNOWN,
  TH_ERROR__VALUE_FORMAT_UNIMPLEMENTED,
  TH_ERROR__VALUE_UNKNOWN_ESCAPE_SEQUENCE,

  TH_ERROR__TYPEIS_SECOND_ARG,
  TH_ERROR__TYPE_UNJOINABLE,
  TH_ERROR__TYPE_INCOMPATIBLE_OP,
  TH_ERROR__TYPE_INCOMPATIBLE_RETURN,

  TH_ERROR__QUALIFIER_NONE,

  TH_ERROR__INTERPRETER_AST_TYPE,
  TH_ERROR__INTERPRETER_DIVIDE_BY_ZERO,
  TH_ERROR__INTERPRETER_OP_UNIMPLEMENTED,
  TH_ERROR__INTERPRETER_TYPE_UNSUPPORTED,
  TH_ERROR__INTERPRETER_VARIABLE_MISSING,

  TH_ERROR__INCLUDE_NO_LEADING_QUOTES,
  TH_ERROR__INCLUDE_NO_TRAILING_QUOTES,
  TH_ERROR__INCLUDE_SELF_REFERENCE,
  TH_ERROR__INCLUDE_UNKNOWN_FILE,

  TH_ERROR__PARSE_UNIMPLEMENTED_OPTION,
  TH_ERROR__PARSE_REPEATED_OPTION,
  TH_ERROR__PARSE_UNKNOWN_OPTION,
  TH_ERROR__PARSE_MISSING_SOURCE_FILE,
  TH_ERROR__PARSE_UNKNOWN_SOURCE_FILE,
} th_error_typeT;

typedef enum{
  TH_ERROR__COMPILER,
  TH_ERROR__COMPILER_DESTRUCTION,            // while ctx is being destroyed.
  TH_ERROR__TYPECHECKER,
  TH_ERROR__PARSE
} th_error_categoryT;

const char* const restrict th_error_strings[] = {
  [TH_ERROR__NONE]                           = "no error, you shouldn't be seeing this. contact devs.\n",
  [TH_ERROR__IMPOSSIBILITY]                  = "an 'impossibility', something that shouldn't happen, just did "
                                                 "(C With Theorems version " TH_VERSION_STR "). "
                                                 "contact devs. " 
                                                 ANSI_COLOUR_RED "ERROR CODE: %08xh" ANSI_COLOUR_RESET ".\n",
  [TH_ERROR__AST_TOO_FEW_OPERANDS]           = "too few operands present for op to be converted into abstract syntax tree format.\n",
  [TH_ERROR__EXPECTED_EXPRESSION]            = "expected expression.\n",
  [TH_ERROR__EXPECTED_IDENTIFIER]            = "expected identifier.\n",

  [TH_ERROR__CLOSED_ROUND_BRACKET]           = "closed round bracket has no respective opened round bracket.\n",

  [TH_ERROR__IF_WRONG]                       = "if statement is constructed erroneously.\n",
  [TH_ERROR__IF_ELSE_NO_PREV]                = "'else' keyword not preceded by 'if'.\n",
  [TH_ERROR__IF_NO_ROUND_BRACKET]            = "if statement not followed by round bracket.\n",
  [TH_ERROR__IF_TERNARY_WRONG]               = "ternary if statement is constructed erroneously.\n",
  [TH_ERROR__IF_TERNARY_ELSE_NO_PREV]        = "':' keyword not preceded by '?', not label either.\n",

  [TH_ERROR__ASSIGNMENT_CONST]               = "assignment to value qualified with '%s' is invalid.\n",
  [TH_ERROR__ASSIGNMENT_RVALUE]              = "assignment to rvalue is invalid.\n",
  [TH_ERROR__ASSIGNMENT_IMMEDIATE]           = "assignment to immediate is invalid.\n",

  [TH_ERROR__DECLARATION_WRONG]              = "declaration is not the first thing on this line.\n",
  [TH_ERROR__DECLARATION_EXPECTED_ID]        = "in declaration, expected identifier.\n",
  [TH_ERROR__DECLARATION_EXPECTED_EQ]        = "in declaration, expected '=' symbol.\n",
  [TH_ERROR__DECLARATION_REDEFINITION]       = "in declaration, variable '%.*s' is redefined.\n",
  [TH_ERROR__DECLARATION_INVALID_TYPE]       = "in declaration, first argument expected to be of type 'type', while instead of type '%s'.\n",
  [TH_ERROR__DECLARATION_INCOMPATIBLE_TYPE]  = "in declaration, expected type is '%s', while effective type is '%s'.\n",

  [TH_ERROR__TYPEDEF_WRONG]                  = "typedef is not the first thing on this line.\n",
  [TH_ERROR__TYPEDEF_EXPECTED_ID]            = "in typedef, expected identifier.\n",
  [TH_ERROR__TYPEDEF_REDEFINITION]           = "in declaration, variable '%.*s' is redefined.\n",
  [TH_ERROR__TYPEDEF_INCOMPLETE_MASTER]      = "in typedef, expected type and alias.\n",

  [TH_ERROR__TOKENISER_INVALID_UNARY]        = "token used as if it were unary, but no unary op associated with it.\n",
  [TH_ERROR__TOKENISER_UNKNOWN_TOKEN]        = "unknown token met during tokenisation; possibly an issue with the compiler.\n",
  [TH_ERROR__TOKENISER_ADJACENT_OPERANDS]    = "identifiers are adjacent with no operator between them, and the former isn't a type nor a qualifier.\n",
  [TH_ERROR__TOKENISER_DOUBLE_QUALIFIERS]    = "double qualifiers are present. very smart, but very dangeros hohoho. I am losing it.\n",

  [TH_ERROR__INDENTATION_DEPTH_NEGATIVE]     = "scope depth is negative, due to extra '}'.\n",
  [TH_ERROR__INDENTATION_DEPTH_TOO_HIGH]     = "at end of tokenisation, indentation depth is not 0.\n",

  [TH_ERROR__TYPEIS_SECOND_ARG]              = "in '::', second argument is not type.\n",
  [TH_ERROR__TYPE_UNJOINABLE]                = "type %s cannot be joined with type %s.\n",
  [TH_ERROR__TYPE_INCOMPATIBLE_OP]           = "in expression, type %s is incompatible with type %s.\n",
  [TH_ERROR__TYPE_INCOMPATIBLE_RETURN]       = "expected return type %s is incompatible with type %s.\n",

  [TH_ERROR__QUALIFIER_NONE]                 = "unknown qualifier.\n",

  [TH_ERROR__INTERPRETER_AST_TYPE]           = "ast node is of type %d, while interpreter dispatched op of type %d. contact devs.\n",
  [TH_ERROR__INTERPRETER_DIVIDE_BY_ZERO]     = "invalid division by zero happened.\n",
  [TH_ERROR__INTERPRETER_OP_UNIMPLEMENTED]   = "operator is unimplemented.\n",
  [TH_ERROR__INTERPRETER_TYPE_UNSUPPORTED]   = "type '%s' does not support specified operation.\n",
  [TH_ERROR__INTERPRETER_VARIABLE_MISSING]   = "could not find variable in variable_ctxT. contact devs.\n",

  [TH_ERROR__VALUE_UNDEFINED]                = "value is used before being defined.\n",        // definition ~ giving type to variable through '::'.
  [TH_ERROR__VALUE_UNASSIGNED]               = "value is used before being assigned.\n",       // assignment ~ giving value to variable through '='.
  [TH_ERROR__VALUE_TOO_FEW_BYTES]            = "immediate is read, but not entirely; only %u bytes are.\n",
  [TH_ERROR__VALUE_CHAR_TOO_LONG]            = "single quotes hold too many characters.\n",
  [TH_ERROR__VALUE_CHAR_TOO_SHORT]           = "data specified by single quotes does not occupy all of quotes.\n",
  [TH_ERROR__VALUE_CHAR_UNFINISHED]          = "char is not properly terminated by final single quote character.\n",
  [TH_ERROR__VALUE_STRING_UNFINISHED]        = "string is not properly terminated by final double quote character.\n",
  [TH_ERROR__VALUE_FORMAT_UNKNOWN]           = "value assumes invalid format.\n",
  [TH_ERROR__VALUE_FORMAT_UNIMPLEMENTED]     = "value assumes format that not yet implemented in the compiler.\n",   // lmfao what a copout.
  [TH_ERROR__VALUE_UNKNOWN_ESCAPE_SEQUENCE]  = "unknown escape sequence.\n",

  [TH_ERROR__INCLUDE_NO_LEADING_QUOTES]      = "'include' not followed by double-quote symbol (\").\n",
  [TH_ERROR__INCLUDE_NO_TRAILING_QUOTES]     = "path specified by 'include' not followed by double-quote symbol (\").\n",
  [TH_ERROR__INCLUDE_SELF_REFERENCE]         = "source file includes itself.\n",
  [TH_ERROR__INCLUDE_UNKNOWN_FILE]           = "in 'include', file '%s' does not exist.\n",

  [TH_ERROR__PARSE_UNIMPLEMENTED_OPTION]     = "command-line option '%s' is not implemented yet.\n",
  [TH_ERROR__PARSE_REPEATED_OPTION]          = "command-line option '%s' is repeated twice.\n",
  [TH_ERROR__PARSE_UNKNOWN_OPTION]           = "command-line option '%s' was not recognised by compiler.\n",
  [TH_ERROR__PARSE_MISSING_SOURCE_FILE]      = "source file is missing.\n",
  [TH_ERROR__PARSE_UNKNOWN_SOURCE_FILE]      = "source file '%s' could not be found.\n"
};

typedef struct{
  char* message;
  th_error_categoryT category;
  rcT* path;
  th_fposT line;
  th_fposT offset;
} th_errorT;

static void th_error_init(
  th_errorT* const restrict error,
  char* const restrict message,
  const th_error_categoryT category,
  rcT* const restrict path,
  const th_fposT line,
  const th_fposT offset
){
  error->message = message;
  error->category = category;
  if(path) rc_own(path);
  error->path = path;
  error->line = line;
  error->offset = offset;
}

typedef struct{
  th_errorT* errors;
} th_error_ctxT;

static th_error_ctxT* th_error_ctx_init(th_error_ctxT* restrict ctx){
  if(!ctx) ctx = malloc(sizeof(*ctx));
  ctx->errors = vfastarr_init(sizeof(*ctx->errors));
  return ctx;
}

static void th_error_ctx_destroy(th_error_ctxT* restrict ctx, const bool freectx){
  const size_t cnt_err = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  for(size_t i = 0; i < cnt_err; i++){
    free(ctx->errors[i].message);
    if(ctx->errors[i].path)
      rc_disown(ctx->errors[i].path);
  }

  vfastarr_destroy(ctx->errors);
  if(freectx) free(ctx);
}

// returns 'true' if no errors are present, 'false' otherwise.
static bool th_error_print(th_error_ctxT* const restrict ctx, const bool freectx){
  const size_t cnt_err = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));

  for(size_t i = 0; i < cnt_err; i++){
    fputs(ANSI_COLOUR_RED "ERROR" ANSI_COLOUR_RESET, stderr);
    if(ctx->errors[i].path){
      fputs(" (", stderr);
      fputs(ANSI_COLOUR_CYAN, stderr);
      fputs(ctx->errors[i].path->str, stderr);
      if(ctx->errors[i].category == TH_ERROR__COMPILER)
        fprintf(stderr, ":%u:%u" ANSI_COLOUR_RESET, ctx->errors[i].line, ctx->errors[i].offset);
      fputc(')', stderr);
    }
    fputs(": ", stderr);
    fputs(ctx->errors[i].message, stderr);
  }

  th_error_ctx_destroy(ctx, freectx);
  return cnt_err == 0;
}

static void th_error_report(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx
){
  const size_t len_message = strlen(th_error_strings[type]);
  char* const restrict message = malloc(len_message + 1);
  strcpy(message, th_error_strings[type]);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__u32(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  const uint32_t value
){
  const size_t len_message = strlen(th_error_strings[type]) + 2*sizeof(value);
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], value);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__u32_2(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  const uint32_t value0, const uint32_t value1
){
  const size_t len_message = strlen(th_error_strings[type]) + 2*sizeof(value0) + 2*sizeof(value1);
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], value0, value1);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__str(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  const char* const restrict string
){
  const size_t len_message = strlen(th_error_strings[type]) + strlen(string);
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], string);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__str_size(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  const char* const restrict string, const size_t s_string
){
  const size_t len_message = strlen(th_error_strings[type]) + s_string;
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], s_string, string);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__str_2(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  const char* const string0, const char* const string1
){
  const size_t len_message = strlen(th_error_strings[type]) + strlen(string0) + strlen(string1);
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], string0, string1);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__type(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  th_variable_ctxT* const restrict variables,
  const th_variableT* const var_type
){
  const th_astT* const ast_type = var_type->internal.type->tree;

  size_t s_type_data;
  char* const restrict type_data = th_type_str_construct(ast_type, variables, &s_type_data);

  const size_t len_message = strlen(th_error_strings[type]) + s_type_data;
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], type_data);
  vfastarr_destroy(type_data);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__type_2(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  th_variable_ctxT* const restrict variables,
  const th_variableT* const var_t0, const th_variableT* const var_t1
){
  const th_astT *const ast_t0 = var_t0->internal.type->tree,
                 *const ast_t1 = var_t1->internal.type->tree;

  size_t s_t0_data, s_t1_data;
  char* const restrict t0_data = th_type_str_construct(ast_t0, variables, &s_t0_data),
      * const restrict t1_data = th_type_str_construct(ast_t1, variables, &s_t1_data);

  const size_t len_message = strlen(th_error_strings[type]) + s_t0_data + s_t1_data;
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], t0_data, t1_data);
  vfastarr_destroy(t0_data); vfastarr_destroy(t1_data);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

static void th_error_report__qualif(
  const th_error_typeT type, const th_error_categoryT category, rcT* const restrict path,
  const th_fposT line, const th_fposT offset,
  th_error_ctxT* const restrict ctx,
  const th_nameT qualif_data
){
  const size_t len_message = strlen(th_error_strings[type]) + strlen(th_qualifier__strings[qualif_data]);
  char* const restrict message = malloc(len_message + 1);
  sprintf(message, th_error_strings[type], th_qualifier__strings[qualif_data]);

  const size_t idx_final = vfastarr_elcnt(ctx->errors, sizeof(*ctx->errors));
  ctx->errors = vfastarr_extend(ctx->errors, 1, sizeof(*ctx->errors));
  th_error_init(ctx->errors + idx_final, message, category, path, line, offset);
}

#endif
