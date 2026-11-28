#ifndef CTH_PARSE_H_INCLUDED
#define CTH_PARSE_H_INCLUDED

// parses command-line options, returns struct holding all of them.
//    cth_opT    ~ controls what operation the compiler's executing.

#include "../common/err/err.h"

// stdlib includes.
#include "help.h"
#include "stddef.h"     // size_t, NULL.
#include "stdint.h"     // uint8_t.
#include "stdlib.h"     // calloc, free.
#include "string.h"     // strncmp.
#include "stdbool.h"    // bool, true, false.

#define CTH_DEFAULT_OPTION CTH_OPTIONS__DEBUG
#define CTH_DEFAULT_DST "program.out"

// note: most of these are left over from other projects.
typedef enum{
  CTH_OPTIONS__REPL = 3,          // Read-Evaluate-Print-Loop.
  CTH_OPTIONS__HELP = 4,          // prints help info.
  CTH_OPTIONS__CHECK = 0,         // checks for type validity of program.
  CTH_OPTIONS__DETOKENISE = 1,    // detokenises tokenised program.
  CTH_OPTIONS__TOKENISE = 6,      // tokenises program.
  CTH_OPTIONS__VERSION = 2,       // compiler version.
  CTH_OPTIONS__CONVERT = 5,       // converts program from cth to c.

  CTH_OPTIONS__NONE = 7,
  CTH_OPTIONS__REPL_STR,          // special REPL version.
  CTH_OPTIONS__COMPILE,
  CTH_OPTIONS__DEFAULT = CTH_OPTIONS__COMPILE
} cth_opT;

// hash function, generated with vfasttables version 1.0.0.
static cth_opT cth_op__hash(const char* const restrict str, const size_t len){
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
  hash %= 6;
  return hash;
}

static cth_opT cth_op__search(const char* const restrict str, const size_t len){
  const cth_opT index = cth_op__hash(str, len);
  char* table[CTH_OPTIONS__NONE] = {
    [CTH_OPTIONS__REPL] = "repl",
    [CTH_OPTIONS__TOKENISE] = "tokenise",
    [CTH_OPTIONS__VERSION] = "version",
    [CTH_OPTIONS__DETOKENISE] = "detokenise",
    [CTH_OPTIONS__HELP] = "help",
    [CTH_OPTIONS__CHECK] = "check",
    [CTH_OPTIONS__CONVERT] = "convert"
  };
  return strncmp(table[index], str, len) == 0? index: CTH_OPTIONS__NONE;
}

typedef struct{
  const char* restrict path_src;
  cth_opT op;
} cth_optionsT;

static void cth_options_destroy(cth_optionsT* const restrict options, const bool freectx){
  free(options);
}

static cth_optionsT* cth_parse(
  cth_optionsT* restrict options,
  const int argc, 
  const char* const restrict* const restrict argv,
  cth_error_ctxT* const restrict error
){
  const bool dynamically_allocated = options == NULL;
  if(dynamically_allocated) options = malloc(sizeof(*options));
  options->path_src = NULL;
// ./cth, instead of erroring out, runs REPLh.
  if(argc == 1){
    options->op = CTH_OPTIONS__REPL;
    return options;
  }
  options->op = CTH_OPTIONS__NONE;

  for(size_t i = 1; i < argc; i++){
    const cth_opT op = cth_op__search(argv[i], strlen(argv[i]));

    if(op == CTH_OPTIONS__NONE) 
      cth_error_report__str(CTH_ERROR__PARSE_UNKNOWN_OPTION, CTH_ERROR__PARSE, NULL, 0, 0, error, argv[i]);
    else if(op == CTH_OPTIONS__HELP){
      cth_parse__help(argv[0]);
      cth_options_destroy(options, dynamically_allocated);
      return NULL;
    }
    else if(op == CTH_OPTIONS__VERSION){
      cth_parse__version();
      cth_options_destroy(options, dynamically_allocated);
      return NULL;
    }
// list of all valid compiler modes/states.
    else if(
      op == CTH_OPTIONS__REPL ||
      op == CTH_OPTIONS__CHECK ||
      op == CTH_OPTIONS__CONVERT ||
      op == CTH_OPTIONS__TOKENISE ||
      op == CTH_OPTIONS__DETOKENISE
    ){
      if(options->op != CTH_OPTIONS__NONE){
        cth_error_report__str(CTH_ERROR__PARSE_REPEATED_OPTION, CTH_ERROR__PARSE, NULL, 0, 0, error, argv[i]);
        continue;
      }
      if(op != CTH_OPTIONS__REPL){
        if(i == argc - 1) break;
        options->path_src = argv[++i];
      }
      else if(i != argc - 1){
        options->op = CTH_OPTIONS__REPL_STR;
        break;
      }
      options->op = op;
    }
  }
// default values.
  if(options->op == CTH_OPTIONS__NONE) options->op = CTH_OPTIONS__DEFAULT;
  if(options->path_src == NULL && options->op != CTH_OPTIONS__REPL && options->op != CTH_OPTIONS__REPL_STR){ 
    cth_error_report(CTH_ERROR__PARSE_MISSING_SOURCE_FILE, CTH_ERROR__PARSE, NULL, 0, 0, error);
    cth_options_destroy(options, dynamically_allocated);
    return NULL;
  }

  return options;
}

#endif
