#ifndef TH_H_INCLUDED
#define TH_H_INCLUDED

// 'Theorems' is a dependent-typed imperative programming language with no runtime.

#include "common/output.h"
#include "common/err/err.h"
#include "common/variables/variables.h"

// returns true on failure, false otherwise.
bool th_compile(const int argc, const char* const restrict argv[]);

#endif

#define TH_IMPLEMENTATION
#ifdef TH_IMPLEMENTATION

#include "repl/repl.h"
#include "parse/parse.h"
#include "common/_common.h"
#include "tokeniser/tokeniser.h"
#include "typecheck/typecheck.h"

bool th_compile(const int argc, const char* const restrict argv[]){
  th_error_ctxT* const restrict err = th_error_ctx_init(NULL);
  th_optionsT* const restrict options = th_parse(NULL, argc, argv, err);
  if(!options){
    th_error_print(err, true);
    return false;
  }

  th__fileT file;
  if(options->op != TH_OPTIONS__REPL && options->op != TH_OPTIONS__REPL_STR){
    file = th_load__map(options->path_src, false);
    if(!file.code){
      th_error_report__str(TH_ERROR__PARSE_MISSING_SOURCE_FILE, TH_ERROR__PARSE, NULL, 0, 0, err, options->path_src);
      th_error_print(err, true);
      th_options_destroy(options, true);
      return false;
    }
  }

  bool success = true;
  switch(options->op){
    case TH_OPTIONS__DETOKENISE:    
      fputs("'th detokeniser' has been deprecated; perhaps it will be added in the future.\n", stderr);
      success = false;
      break;
    case TH_OPTIONS__CHECK:
    case TH_OPTIONS__COMPILE:
    case TH_OPTIONS__CONVERT:
    case TH_OPTIONS__TOKENISE:
      th_variable_ctxT* variables;
      success = th_tokenise(file.code, options->path_src, &variables, err);
      th_variable_ctx_destroy(variables, true);
      break;
    case TH_OPTIONS__REPL:
      th_repl();
      break;
    case TH_OPTIONS__REPL_STR:
      success = th_repl_string(argv[argc-1]);
      break;
    default:
      th_error_report__u32(TH_ERROR__IMPOSSIBILITY, TH_ERROR__PARSE, NULL, 0, 0, err, TH_IMPOSSIBILITY__PARSE_OPTION);
      th_error_print(err, true);
      th_options_destroy(options, true);
      success = false;
  }

  th_load__unmap(file);

  th_options_destroy(options, true);
  th_error_ctx_destroy(err, true);

  return success;
}

#endif
