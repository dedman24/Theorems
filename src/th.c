#define TH_IMPLEMENTATION
#include "th.h"

// TODO: add the very basics of compiler arg processing.

int main(const int argc, const char* argv[]){
  return !th_compile(argc, argv);
}
