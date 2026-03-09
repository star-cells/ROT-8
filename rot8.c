#include "rot8.h"
#include <limits.h>
#include <stdbit.h>
#include <stdio.h>
#include <stdlib.h>

struct rot8_iter {
  rot8_data *mem_now;
  rot8_bytecode *ins_now;
};

void rot8_mem_init(rot8_data **mem) { *mem = malloc(sizeof(**mem)); }

void rot8_mem_free(rot8_data *mem) { free(mem); }

void rot8_ins_init(rot8_bytecode **ins) {
  *ins = malloc(sizeof(**ins) * INS_SIZE);
}

void rot8_ins_free(rot8_bytecode *ins) { free(ins); }

void step_ins(rot8_iter *iter) {
  switch (*iter->ins_now) {
  case STP:
    stp(iter);
    break;
  case BTP:
    btp(iter);
    break;
  case ROR:
    ror(iter);
    break;
  case FLB:
    flb(iter);
    break;
  case BNZ:
    bnz(iter);
    break;
  case RET:
    ret(iter);
    break;
  case OUT:
    putchar((int)out(iter));
    break;
  case INP:
    inp(iter, (rot8_data)getchar());
    break;
  default:;
  }
}

void run(rot8_bytecode *raw_ins, int step) {
  rot8_bytecode *ins;
  rot8_data *mem;
  rot8_mem_init(&mem);
  rot8_ins_init(&ins);
  rot8_iter it;
  rot8_iter_init(&it, mem, ins);
  for (int i = 0; i < step; i++) {
    (it.ins_now)[i] = raw_ins[i];
  }
  for (int i = 0; i < step; i++) {
    step_ins(&it);
    it.ins_now++;
  }
  rot8_mem_free(mem);
  rot8_ins_free(ins);
}

void rot8_iter_init(rot8_iter *iter, rot8_data *mem, rot8_bytecode *ins) {
  iter->mem_now = mem;
  iter->ins_now = ins;
}

void stp(rot8_iter *iter) { iter->ins_now++; }

void btp(rot8_iter *iter) { iter->ins_now--; }

void ror(rot8_iter *iter) {
  *(iter->mem_now) = ((*(iter->mem_now) & 1) << (DATA_WIDTH - 1) |
                      (*(iter->mem_now)) >> 1); // Rotate right pointed data
}

void flb(rot8_iter *iter) { *(iter->mem_now) ^= 1; }

void bnz(rot8_iter *iter) {
  if ((*(iter->mem_now) & 1) == 0) {
    for (; *(iter->ins_now) != RET; iter->ins_now++)
      ;
    iter->ins_now++;
  }
}

void ret(rot8_iter *iter) {
  for (; *(iter->ins_now) != BNZ; iter->ins_now--)
    ;
}

rot8_data out(rot8_iter *iter) { return (*(iter->mem_now)); }

void inp(rot8_iter *iter, rot8_data input) { *(iter->mem_now) = input; }