#ifndef TH_TOKENISER_NAME_H_INCLUDED
#define TH_TOKENISER_NAME_H_INCLUDED

#include "ctx_full.h"                     // tokeniser ctx.
#include "../types/chars.h"               // char, string escape sequence handling.
#include "../types/vtypes.h"              // value types.
#include "../tokeniser/scope.h"           // scopes & stuff.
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
static th_variable__internalT* th_value_decode(
  const char* restrict data, size_t s_data, size_t* const restrict s_raw, th_nameT* const restrict type_raw,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_format_specifier;                      // values can be terminated by format specifier; its length has to be accounted for.
  const th_nameT type = th_vtype(data, s_data, &s_format_specifier, err, path, line, offset);
  if(type == TH_TYPE__VOID) 
    return NULL;
  *type_raw = type;

  int bytes_read, args_read;
  th_variable__internalT* const restrict raw = malloc(sizeof(*raw));
  const bool negated = data[0] == '-';
// I love C.
  enum{ HEX, DECIMAL, OCTAL, BINARY } encoding;
  if(
    s_data > 2 && data[0] == 0 &&
    type != TH_TYPE__F8 && type != TH_TYPE__F16 && type != TH_TYPE__F32 && type != TH_TYPE__F64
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
    case TH_TYPE__F8:
    case TH_TYPE__F16:
      th_error_report(TH_ERROR__VALUE_FORMAT_UNIMPLEMENTED, TH_ERROR__COMPILER, path, line, offset, err);
      free(raw);
      return NULL;
    case TH_TYPE__F32:
      *s_raw = sizeof(float);
      args_read = sscanf(data, "%f%n", &raw->f32, &bytes_read);
      break;
    case TH_TYPE__F64:
      *s_raw = sizeof(double);
      args_read = sscanf(data, "%lf%n", &raw->f64, &bytes_read);
      break;
    case TH_TYPE__U8:
    case TH_TYPE__U16:
    case TH_TYPE__U32:
    case TH_TYPE__U64:
      *s_raw = sizeof(uint64_t);
      switch(encoding){
        case HEX:
          args_read = sscanf(data, "%" SCNx64 "%n", &raw->u64, &bytes_read); 
          if(negated) raw->u64 = -raw->u64;
          break;
        case DECIMAL:
          args_read = sscanf(data, "%" SCNu64 "%n", &raw->u64, &bytes_read);
          break;
        case OCTAL:
          args_read = sscanf(data, "%" SCNo64 "%n", &raw->u64, &bytes_read);
          if(negated) raw->u64 = -raw->u64;
          break;
        case BINARY:
          args_read = th_value_decode__binary(data, s_data, &raw->u64, &bytes_read);
          if(negated) raw->u64 = -raw->u64;
          break;
      }
      break;
    case TH_TYPE__I8:
    case TH_TYPE__I16:
    case TH_TYPE__I32:
    case TH_TYPE__I64:
      *s_raw = sizeof(int64_t);
      switch(encoding){
        case HEX:
          args_read = sscanf(data, "%" SCNx64 "%n", &raw->i64, &bytes_read); 
          if(negated) raw->i64 = -raw->i64;
          break;
        case DECIMAL:
          args_read = sscanf(data, "%" SCNd64 "%n", &raw->i64, &bytes_read);
          break;
        case OCTAL:
          args_read = sscanf(data, "%" SCNo64 "%n", &raw->i64, &bytes_read);
          if(negated) raw->i64 = -raw->i64;
          break;
        case BINARY:
          args_read = th_value_decode__binary(data, s_data, &raw->u64, &bytes_read);
          if(negated) raw->i64 = -raw->i64;
          break;
      }
      break;
    case TH_TYPE__VOID:      // error reported by th_vtype.
      free(raw);
      return NULL;
    default:                  // should not happen, very worrying if it does.
      th_error_report__u32(TH_ERROR__IMPOSSIBILITY, TH_ERROR__COMPILER, path, line, offset, err, TH_IMPOSSIBILITY__NAME_H_DEFAULT);
      free(raw);
      return NULL;
  }

  bytes_read += s_format_specifier;
  if(bytes_read != s_data)
    th_error_report__u32(TH_ERROR__VALUE_TOO_FEW_BYTES, TH_ERROR__COMPILER, path, line, offset, err, bytes_read);
  return raw;
}

// searches for value, creates nameID if it doesn't find any.
// returns 0 on error.
static th_nameT th_value_add(
  const char* const restrict data, const size_t s_data, th_tokeniserT* const restrict tokeniser,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_raw;
  th_nameT type_raw;
  th_variable__internalT* const restrict raw = th_value_decode(data, s_data, &s_raw, &type_raw, err, path, line, offset);
  if(!raw)
    return 0;

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&tokeniser->immed, (const char*)raw, s_raw);
  if(*curr_node){
    free(raw);
    return (*curr_node)->obj;
  }

  const th_nameT id = th_variable_name(tokeniser->variables);
  *curr_node = vfastbst_str_node_init((char*)raw, s_raw, id);
  th_variableT* const restrict var = th_variable_add(tokeniser->variables,
    id,
    (const char*)raw, s_raw, th_typevar(type_raw),                 // typevar is safe to be used here because value_decode is guaranteed to return a normal integer type.
    TH_VARSTATE__FREENAME | TH_VARSTATE__IMMEDIATE
  );
  var->internal = *raw;

  return id;
}

static th_nameT th_char_add(
  const char* const restrict data, const size_t s_data, th_tokeniserT* const restrict tokeniser,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_raw;
  char* const restrict raw = malloc(1);
  *raw = th_vtype_char(data, s_data, true, &s_raw, err, path, line, offset);

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&tokeniser->immed, raw, s_raw);
  if(*curr_node){
    free(raw);
    return (*curr_node)->obj;
  }

  const th_nameT id = th_variable_name(tokeniser->variables);
  *curr_node = vfastbst_str_node_init(raw, s_raw, id);
  th_variableT* const restrict var = th_variable_add(tokeniser->variables, id, raw, s_raw, th_typevar(TH_TYPE__CHAR8), TH_VARSTATE__IMMEDIATE);
  var->internal.char8 = *raw;

  return id;
}

static th_nameT th_string_add(
  const char* const restrict data, const size_t s_data, th_tokeniserT* const restrict tokeniser,
  th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
  size_t s_raw;
  char* const restrict raw = th_vtype_string(data, s_data, &s_raw, err, path, line, offset);

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&tokeniser->immed, raw, s_raw);
  if(*curr_node){
    free(raw);
    return (*curr_node)->obj;
  }

  const th_nameT id = th_variable_name(tokeniser->variables);
  *curr_node = vfastbst_str_node_init(raw, s_raw, id);
  th_variableT* const restrict var = th_variable_add(tokeniser->variables, id, raw, s_raw, th_typevar(TH_TYPE__STRING), TH_VARSTATE__IMMEDIATE);
  var->internal.string = rc_make(raw);

  return id;
}

#endif
