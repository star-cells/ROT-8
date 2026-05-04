#include <stdlib.h>
#include <string.h>

#include "rot8/rot8.h"
#include "rot8/rot8_io.h"

int main(int argc, char **argv) {
    (void)argc;
    char *ins = (char *)malloc(sizeof(char) * INS_SIZE);
    read_tape(argv[1], ins);
    run(ins, strlen(ins) - 1);
    free(ins);
    return (0);
}