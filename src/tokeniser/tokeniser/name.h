#ifndef TH_TOKENISER_NAME_H_INCLUDED
#define TH_TOKENISER_NAME_H_INCLUDED

#include "ctx_full.h"                     // tokeniser ctx.
#include "../types/chars.h"               // char, string escape sequence handling.
#include "../types/vtypes.h"              // value types.
#include "../../common/_common.h"         // error handling & more.

// stdlib includes.
#include "stddef.h"                       // size_t, NULL.
#include "stdint.h"                       // integer types.
#include "stdbool.h"                      // boolean types.
#include "inttypes.h"                     // sscanf formats.

// ascii codes 0x00-0x1F, which are normally not displayed, are used for special name prefixes for certain variables in th_name_ctxT.names.
enum{
  TH_NAME_PFIX__TYPE = 0
};

// decodes binary string, returns 1 on success, 0 otherwise.
static int th_value_decode__binary(
  const char* restrict data, const size_t s_data, uint64_t* const restrict raw, int* const restrict bytes_read
){
  *raw = 0;
  for(*bytes_read = 0; *bytes_read < s_data; (*bytes_read)++){
    if((unsigned char)data[*bytes_read] - '0' > 1) break;    
    *raw = (data[*bytes_read] - '0') << *bytes_read;
  }

  return *bytes_read != 0;
}

// returns NULL on error, reports proper error when this happens so that underlying function doesn't have to.
static th_variable_internalT th_value_decode(
  const char* restrict data, size_t s_data, size_t* const restrict s_internal, th_vtypeE* const restrict t_internal,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_format_specifier;                      // values can be terminated by format specifier; its length has to be accounted for.
  const th_vtypeE type = th_vtype(data, s_data, &s_format_specifier, err, path, line, offset);
  *t_internal = type;
  if(type == TH_VTYPE__ERROR) 
    return TH_VARIABLE_INTERNAL_INITIALISER;

  int bytes_read, args_read;
  th_variable_internalT internal = TH_VARIABLE_INTERNAL_INITIALISER;
  const bool negated = data[0] == '-';
// I love C.
  enum{ HEX, DECIMAL, OCTAL, BINARY } encoding;
  if(
    s_data > 2 && data[0] == 0 &&
    type != TH_VTYPE__F8 && type != TH_VTYPE__F16 && type != TH_VTYPE__F32 && type != TH_VTYPE__F64
  ){
    if(negated){ data++; s_data--; }
    
    if(data[1] == 'x') encoding = HEX;
    else if(data[1] == 'b') encoding = BINARY;
    else if(data[1] == 'o' || (data[1] <= '0' && data[1] >= '9')) encoding = OCTAL;       // supports 0o, leading 0 octal formats.
    else{
      encoding = DECIMAL;
      if(negated){ data--; s_data++; }
    }
    
    if(encoding != DECIMAL){ data += 2; s_data -= 2; }
  }
  else encoding = DECIMAL;

  switch(type){
    case TH_VTYPE__F8:
    case TH_VTYPE__F16:
      th_error_report(TH_ERROR__VALUE_FORMAT_UNIMPLEMENTED, TH_ERROR__COMPILER, path, line, offset, err);
      return TH_VARIABLE_INTERNAL_INITIALISER;
    case TH_VTYPE__F32:
    case TH_VTYPE__F64:
      *s_internal = sizeof(float);
      args_read = sscanf(data, "%lf%n", &internal.efficient.f, &bytes_read);
      break;
    case TH_VTYPE__U8:
    case TH_VTYPE__U16:
    case TH_VTYPE__U32:
    case TH_VTYPE__U64:
      *s_internal = sizeof(uint64_t);
      switch(encoding){
        case HEX:
          args_read = sscanf(data, "%" SCNx64 "%n", &internal.efficient.u, &bytes_read); 
          if(negated) internal.efficient.u = -internal.efficient.u;
          break;
        case DECIMAL:
          args_read = sscanf(data, "%" SCNu64 "%n", &internal.efficient.u, &bytes_read);
          break;
        case OCTAL:
          args_read = sscanf(data, "%" SCNo64 "%n", &internal.efficient.u, &bytes_read);
          if(negated) internal.efficient.u = -internal.efficient.u;
          break;
        case BINARY:
          args_read = th_value_decode__binary(data, s_data, &internal.efficient.u, &bytes_read);
          if(negated) internal.efficient.u = -internal.efficient.u;
          break;
      }
      break;
    case TH_VTYPE__I8:
    case TH_VTYPE__I16:
    case TH_VTYPE__I32:
    case TH_VTYPE__I64:
      *s_internal = sizeof(int64_t);
      switch(encoding){
        case HEX:
          args_read = sscanf(data, "%" SCNx64 "%n", &internal.efficient.i, &bytes_read); 
          if(negated) internal.efficient.i = -internal.efficient.i;
          break;
        case DECIMAL:
          args_read = sscanf(data, "%" SCNd64 "%n", &internal.efficient.i, &bytes_read);
          break;
        case OCTAL:
          args_read = sscanf(data, "%" SCNo64 "%n", &internal.efficient.i, &bytes_read);
          if(negated) internal.efficient.i = -internal.efficient.i;
          break;
        case BINARY:
          args_read = th_value_decode__binary(data, s_data, &internal.efficient.u, &bytes_read);
          if(negated) internal.efficient.i = -internal.efficient.i;
          break;
      }
      break;
  }

  bytes_read += s_format_specifier;
  if(bytes_read != s_data)
    th_error_report__u32(TH_ERROR__VALUE_TOO_FEW_BYTES, TH_ERROR__COMPILER, path, line, offset, err, bytes_read);
  return internal;
}

// searches for value, creates nameID if it doesn't find any.
// returns 0 on error.
static th_nameT th_value_add(
  const char* const restrict data, const size_t s_data, th_tokeniserT* const restrict tokeniser,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_internal;
  th_vtypeE t_internal;
  th_variable_internalT internal = th_value_decode(data, s_data, &s_internal, &t_internal, err, path, line, offset);
  if(t_internal == TH_VTYPE__ERROR)
    return 0;
  const th_nameT t_name = th_name_search(&tokeniser->scope, th_vtype__nametable[t_internal], strlen(th_vtype__nametable[t_internal]));
  if(!t_name){
    th_error_report(TH_ERROR__MISSING_STDCOMPILER, TH_ERROR__COMPILER, path, line, offset, err);
    return 0;
  }
  th_variableT* const t_var = th_variable_search(tokeniser->variables, t_name);

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&tokeniser->immed, (const char*)&internal.efficient, s_internal);
  if(*curr_node)
    return (*curr_node)->obj;

  const th_nameT id = th_variable_name(tokeniser->variables, &tokeniser->scope);
  *curr_node = vfastbst_str_node_init((char*)&internal.efficient, s_internal, id);
  th_variableT* const restrict var = th_variable_add(
    tokeniser->variables, id,
    NULL, 0,
    th_ast_acquire(t_var->internal.canonical),
    TH_VARSTATE__FREENAME|TH_VARSTATE__IMMEDIATE|TH_VARSTATE__EFFICIENT
  );
  var->internal = internal;

  return id;
}

static th_nameT th_char_add(
  const char* const restrict data, const size_t s_data, th_tokeniserT* const restrict tokeniser,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_internal;
  th_variable_internalT internal = { .efficient.i = th_vtype_char(data, s_data, true, &s_internal, err, path, line, offset), .canonical = NULL };

  const th_nameT t_name = th_name_search(&tokeniser->scope, th_vtype__nametable[TH_VTYPE__CHAR8], strlen(th_vtype__nametable[TH_VTYPE__CHAR8]));
  if(!t_name){
    th_error_report(TH_ERROR__MISSING_STDCOMPILER, TH_ERROR__COMPILER, path, line, offset, err);
    return 0;
  }
  th_variableT* const t_var = th_variable_search(tokeniser->variables, t_name);

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&tokeniser->immed, (const char*)&internal.efficient, s_internal);
  if(*curr_node)
    return (*curr_node)->obj;

  const th_nameT id = th_variable_name(tokeniser->variables, &tokeniser->scope);
  *curr_node = vfastbst_str_node_init((char*)&internal.efficient, s_internal, id);
  th_variableT* const restrict var = th_variable_add(
    tokeniser->variables, id,
    NULL, 0,
    th_ast_acquire(t_var->internal.canonical),
    TH_VARSTATE__FREENAME|TH_VARSTATE__IMMEDIATE|TH_VARSTATE__EFFICIENT
  );
  var->internal = internal;

  return id;
}

static th_nameT th_string_add(
  const char* const restrict data, const size_t s_data, th_tokeniserT* const restrict tokeniser,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_internal;
  th_variable_internalT internal = th_vtype_string(data, s_data, &s_internal, err, path, line, offset);

  const th_nameT t_name = th_name_search(&tokeniser->scope, th_vtype__nametable[TH_VTYPE__STRING], strlen(th_vtype__nametable[TH_VTYPE__STRING]));
  if(!t_name){
    th_error_report(TH_ERROR__MISSING_STDCOMPILER, TH_ERROR__COMPILER, path, line, offset, err);
    return 0;
  }
  th_variableT* const t_var = th_variable_search(tokeniser->variables, t_name);

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&tokeniser->immed, (const char*)&internal.efficient, s_internal);
  if(*curr_node)
    return (*curr_node)->obj;

  const th_nameT id = th_variable_name(tokeniser->variables, &tokeniser->scope);
  *curr_node = vfastbst_str_node_init((char*)&internal.efficient, s_internal, id);
  th_variableT* const restrict var = th_variable_add(
    tokeniser->variables, id,
    NULL, 0,
    th_ast_acquire(t_var->internal.canonical),
    TH_VARSTATE__FREENAME|TH_VARSTATE__IMMEDIATE|TH_VARSTATE__EFFICIENT
  );
  return id;
}

#endif
