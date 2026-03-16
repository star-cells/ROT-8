#include "rot8.h"
// #include "rot8_error.h"
#include "rot8_io.h"
#include "rot8_mem.h"
#include <limits.h>
#include <stdbit.h>

struct rot8_iter {
  rot8_data *mem_now;
  rot8_ins *ins_now;
};

void step_ins(rot8_iter *iter) {
  switch (iter->ins_now->bytecode) {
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
    rot8_out_io(iter);
    break;
  case INP:
    rot8_inp_io(iter);
    break;
  default:;
  }
  iter->ins_now ++;
}

void run(rot8_bytecode *raw_ins, int step) {
  rot8_ins *ins;
  rot8_data *mem;
  rot8_mem_init(&mem);
  rot8_ins_init(&ins);
  rot8_iter it;
  rot8_iter_init(&it, mem, ins);
  int i = 0;
  for (i = 0; i < step; i++) {
    (it.ins_now)[i].bytecode = raw_ins[i];
    (it.ins_now)[i].jump_check = false;
  }
  for (i = 0; (it.ins_now)!=(ins+step); i++) {
    step_ins(&it);
  }
  rot8_mem_free(mem);
  rot8_ins_free(ins);
}

void rot8_iter_init(rot8_iter *iter, rot8_data *mem, rot8_ins *ins) {
  iter->mem_now = mem;
  iter->ins_now = ins;
}

void stp(rot8_iter *iter) { iter->mem_now++; }

void btp(rot8_iter *iter) { iter->mem_now--; }

void ror(rot8_iter *iter) {
  *(iter->mem_now) = ((*(iter->mem_now) & 1) << (DATA_WIDTH - 1) |
                      (*(iter->mem_now)) >> 1); // Rotate right pointed data
}

void flb(rot8_iter *iter) { *(iter->mem_now) ^= 1; }

void bnz(rot8_iter *iter) {
  if ((*(iter->mem_now) & 1) == 0) {
    iter->ins_now->jump_check = false;
    for (; iter->ins_now->bytecode != RET; iter->ins_now++)
      ;
    return;
  }
  iter->ins_now->jump_check = true;
  return;
}

void ret(rot8_iter *iter) {
  for (; iter->ins_now->bytecode != BNZ || iter->ins_now->jump_check != true;
       iter->ins_now--)
    ;
  iter->ins_now--;
}

rot8_data out(rot8_iter *iter) { return (*(iter->mem_now)); }

void inp(rot8_iter *iter, rot8_data input) { *(iter->mem_now) = input; }