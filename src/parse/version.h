#ifndef TH_PARSE_VERSION_H_INCLUDED
#define TH_PARSE_VERSION_H_INCLUDED

#include "../common/ansi_colours.h"

// stdlib includes.
#include "stdio.h"              // printf.

#define TH_VERSION_STR "1.0"

static void th_parse__version(){
// so pretty :PPPPPP.
  puts(
    ANSI_COLOUR_GREEN
    "C With Theorems version " TH_VERSION_STR
    ANSI_COLOUR_RESET
    ", copyright 0xded "
    ANSI_COLOUR_CYAN
    "(https://github.com/dedman24)"
    ANSI_COLOUR_RESET
    "."
  );
}

#endif
