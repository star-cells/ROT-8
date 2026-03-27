#ifndef ROT8_MEM_H
#define ROT8_MEM_H
#include "rot8/rot8.h"

void rot8_mem_init(rot8_data **mem);
void rot8_mem_free(rot8_data *mem);

void rot8_ins_init(rot8_bytecode **ins);
void rot8_ins_free(rot8_bytecode *ins);

#endif
