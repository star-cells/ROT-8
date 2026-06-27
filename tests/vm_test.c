#include <string.h>

#include "rot8/rot8.h"
#include "rot8/rot8_io.h"

int main(int argc, char **argv) {
    (void)argc;
    char ins[INS_SIZE];
    read_tape(argv[1], ins);
    rot8_run(ins, strlen(ins));
    return (0);
}