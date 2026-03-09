#include "rot8.h"

int main() {
  rot8_bytecode ins[] = {INP, FLB, OUT};
  run(ins, 3);
  return (0);
}