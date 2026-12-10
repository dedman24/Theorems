#ifndef TH_PARSE_H_INCLUDED
#define TH_PARSE_H_INCLUDED

// parses command-line options, returns struct holding all of them.
//    th_opT    ~ controls what operation the compiler's executing.

#include "help.h"
#include "../common/err/err.h"

// stdlib includes.
#include "stddef.h"     // size_t, NULL.
#include "stdint.h"     // uint8_t.
#include "stdlib.h"     // calloc, free.
#include "string.h"     // strncmp.
#include "stdbool.h"    // bool, true, false.

#define TH_DEFAULT_OPTION TH_OPTIONS__DEBUG
#define TH_DEFAULT_DST "program.out"

// note: most of these are left over from other projects.
typedef enum{
  TH_OPTIONS__REPL = 3,          // Read-Evaluate-Print-Loop.
  TH_OPTIONS__HELP = 4,          // prints help info.
  TH_OPTIONS__CHECK = 0,         // checks for type validity of program.
  TH_OPTIONS__DETOKENISE = 1,    // detokenises tokenised program.
  TH_OPTIONS__TOKENISE = 6,      // tokenises program.
  TH_OPTIONS__VERSION = 2,       // compiler version.
  TH_OPTIONS__CONVERT = 5,       // converts program from th to c.

  TH_OPTIONS__NONE = 7,
  TH_OPTIONS__REPL_STR,          // special REPL version.
  TH_OPTIONS__COMPILE,
  TH_OPTIONS__DEFAULT = TH_OPTIONS__COMPILE
} th_opT;

// hash function, generated with vfasttables version 1.0.0.
static th_opT th_op__hash(const char* const restrict str, const size_t len){
  if(len > 127) return 0;
// associated values generated for hash function.
  const uint8_t associated_values[] = {
    21,23,70,28,75,112,34,68,6,61,7,186,194,248,79,79,
    58,96,123,19,29,167,15,91,6,59,214,189,125,76,181,4,
    141,253,170,140,127,180,109,17,194,154,31,58,116,239,43,91,
    67,180,234,129,202,114,122,108,36,48,166,223,71,41,86,162,
    90,94,2,125,121,148,36,136,165,52,123,123,88,113,72,59,
    243,234,232,148,125,75,240,193,104,91,254,101,38,150,101,241,
    155,171,229,105,127,149,89,174,41,141,136,145,95,39,45,137,
    114,182,226,130,182,202,46,188,206,197,146,209,37,27,4,53
  };
  const size_t indices[] = {
    0 
  };
  uint8_t hash = associated_values[len];
  for(size_t i = 0; i < sizeof(indices)/sizeof(*indices); i++)
    hash += associated_values[str[indices[i] % len]];
  hash %= TH_OPTIONS__NONE;
  return hash;
}

static th_opT th_op__search(const char* const restrict str, const size_t len){
  const th_opT index = th_op__hash(str, len);
  char* table[TH_OPTIONS__NONE] = {
    [TH_OPTIONS__REPL] = "repl",
    [TH_OPTIONS__TOKENISE] = "tokenise",
    [TH_OPTIONS__VERSION] = "version",
    [TH_OPTIONS__DETOKENISE] = "detokenise",
    [TH_OPTIONS__HELP] = "help",
    [TH_OPTIONS__CHECK] = "check",
    [TH_OPTIONS__CONVERT] = "convert"
  };
  return strncmp(table[index], str, len) == 0? index: TH_OPTIONS__NONE;
}

typedef struct{
  const char* restrict path_src;
  th_opT op;
} th_optionsT;

static void th_options_destroy(th_optionsT* const restrict options, const bool freectx){
  free(options);
}

static th_optionsT* th_parse(
  th_optionsT* restrict options,
  const int argc, 
  const char* const restrict* const restrict argv,
  th_error_ctxT* const restrict error
){
  const bool dynamically_allocated = options == NULL;
  if(dynamically_allocated) options = malloc(sizeof(*options));
  options->path_src = NULL;
// ./th, instead of erroring out, runs REPLh.
  if(argc == 1){
    options->op = TH_OPTIONS__REPL;
    return options;
  }
  options->op = TH_OPTIONS__NONE;

  for(size_t i = 1; i < argc; i++){
    const th_opT op = th_op__search(argv[i], strlen(argv[i]));

    if(op == TH_OPTIONS__NONE) 
      th_error_report__str(TH_ERROR__PARSE_UNKNOWN_OPTION, TH_ERROR__PARSE, NULL, 0, 0, error, argv[i]);
    else if(op == TH_OPTIONS__HELP){
      th_parse__help(argv[0]);
      th_options_destroy(options, dynamically_allocated);
      return NULL;
    }
    else if(op == TH_OPTIONS__VERSION){
      th_parse__version();
      th_options_destroy(options, dynamically_allocated);
      return NULL;
    }
// list of all valid compiler modes/states.
    else if(
      op == TH_OPTIONS__REPL ||
      op == TH_OPTIONS__CHECK ||
      op == TH_OPTIONS__CONVERT ||
      op == TH_OPTIONS__TOKENISE ||
      op == TH_OPTIONS__DETOKENISE
    ){
      if(options->op != TH_OPTIONS__NONE){
        th_error_report__str(TH_ERROR__PARSE_REPEATED_OPTION, TH_ERROR__PARSE, NULL, 0, 0, error, argv[i]);
        continue;
      }
      if(op != TH_OPTIONS__REPL){
        if(i == argc - 1) break;
        options->path_src = argv[++i];
      }
      else if(i != argc - 1){
        options->op = TH_OPTIONS__REPL_STR;
        break;
      }
      options->op = op;
    }
  }
// default values.
  if(options->op == TH_OPTIONS__NONE) options->op = TH_OPTIONS__DEFAULT;
  if(options->path_src == NULL && options->op != TH_OPTIONS__REPL && options->op != TH_OPTIONS__REPL_STR){ 
    th_error_report(TH_ERROR__PARSE_MISSING_SOURCE_FILE, TH_ERROR__PARSE, NULL, 0, 0, error);
    th_options_destroy(options, dynamically_allocated);
    return NULL;
  }

  return options;
}

#endif
