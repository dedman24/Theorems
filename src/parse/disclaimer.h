#ifndef TH_PARSE_DISCLAIMER_H_INCLUDED
#define TH_PARSE_DISCLAIMER_H_INCLUDED

#include "../common/ansi_colours.h"

// stdlib includes.
#include "stdio.h"              // printf.

static void th_parse__disclaimer(){
// so pretty :PPPPPP.
  puts(
    ANSI_COLOUR_RED
    "DISCLAIMER: " 
    ANSI_COLOUR_RESET
    "ill-typed programs "
    ANSI_COLOUR_RED
    "may segfault"
    ANSI_COLOUR_RESET
    " since no typechecker has been implemented yet."
  );
}

#endif
