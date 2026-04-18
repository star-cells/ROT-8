#include "rot8/rot8_mem.h"

#include <stdlib.h>
#include <string.h>

#include "rot8/rot8.h"

void rot8_mem_init(rot8_data **mem) {
    *mem = malloc(sizeof(**mem) * MEM_SIZE);
    memset(*mem, 0, sizeof(**mem) * MEM_SIZE);
}

void rot8_mem_free(rot8_data *mem) { free(mem); }

void rot8_ins_init(rot8_bytecode **ins) {
    *ins = malloc(sizeof(**ins) * INS_SIZE);
}

void rot8_ins_free(rot8_bytecode *ins) { free(ins); }
