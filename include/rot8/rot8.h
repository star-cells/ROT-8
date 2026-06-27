#ifndef ROT8_H
#define ROT8_H

#include <stdbool.h>
#include <stdint.h>

#define MEM_SIZE 256
#define INS_SIZE 65536

typedef uint8_t rot8_data;
typedef uint8_t rot8_loop_depth;
typedef uint32_t rot8_ins_size;

// #define DATA_WIDTH (sizeof(rot8_data) * CHAR_BIT)
#define CELL_SIZE 8

#define ROT8_BC_TO_CHAR(bc) ("><+-[].,"[(bc)])

typedef enum {
    STP,  // Step Tape Pointer,'>'
    BTP,  // Back Tape Pointer,'<'
    ROR,  // ROtate Right,'-'
    FLB,  // Flip Last Bit,'+'
    BIZ,  // Branch If Zero,'['
    RNZ,  // Return Not Zero,']'
    OUT,  // OUTput byte,'.'
    INP,  // INPut byte,','
} rot8_bytecode;

typedef struct rot8_iter rot8_iter;

void rot8_iter_init(rot8_iter *iter, rot8_data *mem, rot8_bytecode *ins);
// void rot8_iter_free(rot8_iter *iter);

void step_ins(rot8_iter *iter);

void rot8_stp(rot8_iter *iter);
void rot8_btp(rot8_iter *iter);
void rot8_ror(rot8_iter *iter);
void rot8_flb(rot8_iter *iter);
void rot8_biz(rot8_iter *iter);
void rot8_rnz(rot8_iter *iter);
rot8_data rot8_out(rot8_iter *iter);
void rot8_inp(rot8_iter *iter, rot8_data input);

void rot8_run(char raw_ins[], rot8_ins_size step);

#endif