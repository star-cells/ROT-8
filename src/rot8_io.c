#include "rot8/rot8_io.h"

#include <stdio.h>

void rot8_out_io(rot8_iter *it) {
    // putchar(out(it));
    printf("%d\n", out(it));
}
void rot8_inp_io(rot8_iter *it) {
    int n;
    scanf("%d", &n);
    inp(it, n);
}
