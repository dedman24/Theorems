#ifndef TH_TOKENISER_TYPES_VTYPE_H_INCLUDED
#define TH_TOKENISER_TYPES_VTYPE_H_INCLUDED

// tokenises value types.

#include "../../common/_common.h"       // error ctx.

// stdlib includes.
#include "stddef.h"                     // size_t, NULL.
#include "stdint.h"                     // int types.
#include "string.h"                     // strncmp.

// hash function, generated with vfasttables version 1.1.0.
static th_nameT th_vtype__hash(const char* str, const size_t len){
// associated values generated for hash function.
// hand-optimised B))).
    const uint8_t associated_values[] = {
        [2] = 5,
        [3] = 5,
        ['u'] = 0,
        ['i'] = 8,
        ['8'] = 4,
        ['1'] = 6,
        ['3'] = 8,
        ['6'] = 10,
    };
    if(len > 3) return 0;

    const size_t indices[] = {
        1, 0
    };
    uint8_t hash = associated_values[len];
    for(size_t i = 0; i < sizeof(indices)/sizeof(*indices); i++){
        hash += associated_values[str[indices[i] % len]];
    }
    return hash;
}

static th_nameT th_vtype__search(const char* const restrict str, const size_t len){
    if(!len) return TH_TYPE__NONE;
    const th_nameT index = th_vtype__hash(str, len);
    char* table[] = {
       [TH_TYPE__U8]  = "u8",
       [TH_TYPE__U16] = "u16",
       [TH_TYPE__U32] = "u32",
       [TH_TYPE__U64] = "u64",

       [TH_TYPE__I8]  = "i8",
       [TH_TYPE__I16] = "i16",
       [TH_TYPE__I32] = "i32",
       [TH_TYPE__I64] = "i64"
    };
    return table[index] && strncmp(table[index], str, len) == 0? index: TH_TYPE__NONE;
}

// really it should be encoding (hex, decimal, octal, binary) + type (whatever :ppp).
static th_nameT th_vtype(
    const char* const restrict data, const size_t s_data, size_t* const restrict s_format_specifier,
    th_error_ctxT* const restrict err, rcT* const restrict path, const th_fposT line, const th_fposT offset
){
    if(s_data >= 3){
        const size_t max = strcspn(data, "iu");
        if(max > s_data) goto SKIP_SEARCH;
        const th_nameT type = th_vtype__search(data + max, s_data - max);
        if(type == TH_TYPE__NONE)
            th_error_report(TH_ERROR__VALUE_FORMAT_UNKNOWN, TH_ERROR__COMPILER, path, line, offset, err);
        else
            *s_format_specifier = s_data - max;
        return type;
    }
SKIP_SEARCH:
    const char* const restrict period = strchr(data, '.');
    if(period && period - data < s_data){
        if(data[s_data - 1] == 'f'){
            *s_format_specifier = 1;
            return TH_TYPE__F32;
        }
        *s_format_specifier = 0;
        return TH_TYPE__F64;
    }
// default type for literals.
    *s_format_specifier = 0;
    return TH_TYPE__I32;
}

#endif
