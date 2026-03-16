#ifndef ROT8_H
#define ROT8_H

#include <stdbool.h>
#include <stdint.h>

#define MEM_SIZE 256
#define INS_SIZE 16384
#define JUMP_TABLE_SIZE INS_SIZE

typedef uint8_t rot8_data;

#define DATA_WIDTH (sizeof(rot8_data) * CHAR_BIT)

typedef enum {
  STP, // Step Tape Pointer,'>'
  BTP, // Back Tape Pointer,'<'
  ROR, // ROtate Right,'-'
  FLB, // Flip Last Bit,'+'
  BNZ, // Branch Not Zero,'['
  RET, // RETurn,']'
  OUT, // OUTput byte,'.'
  INP, // INPut byte,','
} rot8_bytecode;

typedef struct rot8_ins {
  rot8_bytecode bytecode;
  bool jump_check;
} rot8_ins;

typedef struct rot8_iter rot8_iter;

void rot8_iter_init(rot8_iter *iter, rot8_data *mem, rot8_ins *ins);
// void rot8_iter_free(rot8_iter *iter);

void step_ins(rot8_iter *iter);

void stp(rot8_iter *iter);
void btp(rot8_iter *iter);
void ror(rot8_iter *iter);
void flb(rot8_iter *iter);
void bnz(rot8_iter *iter);
void ret(rot8_iter *iter);
rot8_data out(rot8_iter *iter);
void inp(rot8_iter *iter, rot8_data input);

void run(rot8_bytecode *raw_ins, int step);

#endif