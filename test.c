#include "rot8.h"

int main(int argc,char **argv) {
  (void)argc;
  (void)argv;
  rot8_bytecode ins[] = {
    FLB,ROR,FLB,ROR,FLB,ROR,FLB,ROR,FLB,ROR,ROR,ROR,ROR,BNZ,STP,FLB,OUT,BTP,FLB,ROR,RET
  };
  run(ins, sizeof(ins) / sizeof(ins[0]));
  return (0);
}