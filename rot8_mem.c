#include "rot8_mem.h"
#include <stdlib.h>

void rot8_mem_init(rot8_data **mem) { *mem = malloc(sizeof(**mem)); }

void rot8_mem_free(rot8_data *mem) { free(mem); }

void rot8_ins_init(rot8_ins **ins) { *ins = malloc(sizeof(**ins) * INS_SIZE); }

void rot8_ins_free(rot8_ins *ins) { free(ins); }