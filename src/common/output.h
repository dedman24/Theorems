#ifndef TH_COMMON_OUTPUT_H_INCLUDED
#define TH_COMMON_OUTPUT_H_INCLUDED

// stdlib includes.
#include "stdio.h"                    // file handling.

typedef void* th_outputT;
void th_output_destroy(th_outputT out);
static void th_output_print(th_outputT out, FILE* const restrict fd_out);


#ifdef TH_IMPLEMENTATION

#include "linking/vfastarr.h"         // vfastarr type & handling.

static th_outputT th_output_init(){
  return vfastarr_init(1);
}

void th_output_destroy(th_outputT out){
  vfastarr_destroy(out);
}

static th_outputT th_output_add(th_outputT output, void* const restrict data, const size_t len){
  return vfastarr_append(output, data, len);
}

static void th_output_print(th_outputT out, FILE* const restrict fd_out){
  fwrite(out, vfastarr_size(out), 1, fd_out);
}

#endif

#endif
