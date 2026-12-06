#include "string.h"
#include "stddef.h"
#include "stdint.h"

typedef enum{
    vfasttables_NONE = 128
} vfasttables_enum;
// hash function, generated with vfasttables version 1.1.0.
vfasttables_enum vfasttables_hash(char* str, const size_t len){
    if(len > 127) return 0;
// associated values generated for hash function.
    const uint8_t associated_values[] = {
    };
    const size_t indices[] = {
        5,         0 
    };
    uint8_t hash = associated_values[len];
    for(size_t i = 0; i < sizeof(indices)/sizeof(*indices); i++){
        hash += associated_values[str[indices[i] % len]];
    }
    hash %= 128;
    return hash;
}

vfasttables_enum vfasttables_search(char* const restrict str, const size_t len){
    const vfasttables_enum index = vfasttables_hash(str, len);
    char* table[128] = {

    };
    return table[index] && strncmp(table[index], str, len) == 0? index: vfasttables_NONE;
}
