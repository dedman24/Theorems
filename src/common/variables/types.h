#ifndef TH_COMMON_VARIABLES_DEFINITIONS_H_INCLUDED
#define TH_COMMON_VARIABLES_DEFINITIONS_H_INCLUDED

#include "ctx.h"                    // variables.
#include "../tok.h"                 // nameT & frens.
#include "../ast/ctx.h"             // ast stuff.
#include "../linking/vfastarr.h"    // vfastarr stuff.

// stdlib includes.
#include "string.h"                 // strlen.

enum{
  TH_TYPE__TYPE          = 1,
  TH_TYPE__START         = 3,
};

// possibly avoid c-like type names?
const char* const restrict th_type__string[] = {
  [TH_TYPE__TYPE]          = "type",
};

th_variableT* th_type__var;

#endif
