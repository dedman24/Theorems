#ifndef TH_COMMON_VARIABLES_BASICS_H_INCLUDED
#define TH_COMMON_VARIABLES_BASICS_H_INCLUDED

#include "ctx.h"
#include "types.h"

#define TH_NAME__NULL (TH_QUALIFIER_MAX)
#define TH_NAME__FALSE (TH_NAME__NULL+2)
#define TH_NAME__TRUE (TH_NAME__FALSE+2)
#define TH_NAME__ID_START (TH_NAME__TRUE+2)

#define TH_NULL__UNDERLYING ((uintptr_t)0)

const char* const restrict th_variable_name__NULL = "NULL";
const char* const restrict th_variable_name__true = "true";
const char* const restrict th_variable_name__false = "false";

th_variableT* restrict th_variable__NULL;
th_variableT* restrict th_variable__true;
th_variableT* restrict th_variable__false;

static void th_variable_ctx_init__basic(th_variable_ctxT* const restrict ctx){
  {
    th_variable__NULL = th_variable_add(ctx, 
      TH_NAME__NULL, th_variable_name__NULL, strlen(th_variable_name__NULL),
      th_typevar(TH_TYPE__NULLPTR), TH_VARSTATE__IMMEDIATE
    );
    th_variable__NULL->internal.ptr = TH_NULL__UNDERLYING;
  }
  {
    th_variable__true = th_variable_add(ctx, 
      TH_NAME__TRUE, th_variable_name__true, strlen(th_variable_name__true),
      th_typevar(TH_TYPE__BOOLEAN), TH_VARSTATE__IMMEDIATE
    );
    th_variable__true->internal.boolean = true;
  }
  {
    th_variable__false = th_variable_add(ctx, 
      TH_NAME__FALSE, th_variable_name__false, strlen(th_variable_name__false),
      th_typevar(TH_TYPE__BOOLEAN), TH_VARSTATE__IMMEDIATE
    );
    th_variable__false->internal.boolean = false;
  }
}

#endif
