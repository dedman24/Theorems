#ifndef TH_REPL_H_INCLUDED
#define TH_REPL_H_INCLUDED

// this file handles repl stuff.
// we want an interface that evaluates whatever's written to stdin terminated by a semicolon & executes it.
// this means that '2+3' does nothing, while '2+3;' prints out 5, or of whatever arithmetic expression is in stdin.
// also supports piping, like with python3; `echo "whatever;" | ./th repl` has the same effect as writing `whatever;` by hand.

#include "../parse/version.h"             // relevant msg.
#include "../parse/disclaimer.h"          // relevant msg.

#include "../common/_common.h"
#include "../typecheck/dispatch.h"        // obtaining dispatch type.
#include "../common/ansi_colours.h"       // all manners of colours.
#include "../tokeniser/tokeniser.h"       // tokeniser stuff.
#include "../typecheck/typecheck.h"       // typechecker.

// stdlib includes.
#include "stdio.h"              // fgetc, stdin, stderr, stdout.
#include "inttypes.h"           // integer type output.

// posix stuff.
#include "unistd.h"             // isatty.

static bool th_repl__line(const char* const restrict code, th_tokeniserT* const restrict tokeniser){
  const size_t s_code = vfastarr_size(code);
  if(!s_code) return true;

  th_error_ctxT err; th_error_ctx_init(&err);
  th_outputT tokenised = th_tokenise__repl(code, "repl", tokeniser, &err);

  if(th_typecheck(tokenised, tokeniser->variables, NULL, &err))
    puts("TYPECHECKS.");
  else
    puts("DOES NOT TYPECHECK.");

  th_ast_destroy(tokenised);
  return th_error_print(&err, false);
}

// loop that evaluates everything coming from stdin.
static th_outputT th_repl(void){
// to detect whether piping from stdout of another process is used, or this is just a normal user interface.
  const bool ishuman = isatty(STDIN_FILENO);
  if(ishuman){
    th_parse__version();
    th_parse__disclaimer();
    fwrite("> ", 2, 1, stdout);
    fflush(stdout);
  }

  th_tokeniserT tokeniser; th_tokeniser_init(&tokeniser);
  unsigned lvl_scope = 0;

  char* restrict line = vfastarr_init(sizeof(*line));
  while(1){
    const char c = fgetc(stdin);
    if(c == EOF){
      if(ishuman) continue;
      else break;
    }
    line = vfastarr_append(line, &c, sizeof(char));

    if(c == '\n' && ishuman){
      fwrite("> ", 2, 1, stdout);
      fflush(stdout);
    }
    else if(c == '{') lvl_scope++;
    else if(c == '}' && lvl_scope) lvl_scope--;
    else if(c == ';' && !lvl_scope){        // execute REPLed code, empty line.
      line = vfastarr_append(line, "\0", 1);
      th_repl__line(line, &tokeniser);
      vfastarr_empty(line);
    }
  }
// for some reason doesn't work with this, figure it out smartass.
/*
  for(size_t i = 0; i < vfastarr_size(line); i++)
    printf("%02x", line[i]);
  puts("");

  if(!ishuman){
    vfastarr_append(line, ";", sizeof(";"));      // appends ';\0'. TODO: enable.
    th_repl__line(line);
  }
*/
  th_astT* const restrict program = th_tokeniser_destroy(&tokeniser, NULL, NULL, NULL);
  th_ast_destroy(program);
  vfastarr_destroy(line);
  return NULL;
}

// REPL on string.
static bool th_repl_string(const char* restrict string){
  th_tokeniserT tokeniser; th_tokeniser_init(&tokeniser);
  const char* const og_str = string;

  const bool success = th_repl__line(string, &tokeniser);

  th_astT* const restrict program = th_tokeniser_destroy(&tokeniser, NULL, NULL, NULL);
  th_ast_destroy(program);
  return success;
}

#endif
