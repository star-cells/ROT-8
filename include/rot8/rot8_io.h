#ifndef ROT8_IO_H
#define ROT8_IO_H

#include "rot8/rot8.h"

void rot8_out_io(rot8_iter *it);
void rot8_inp_io(rot8_iter *it);

void read_tape(const char *filename, char *tape);

#endif
