#include "rot8/rot8.h"

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    char ins[] = "-+-+-+-+-+-+-+-+-+>-+-+-+-+++++<[->[-.-+.-]<-+-]";
    run(ins, sizeof(ins) / sizeof(ins[0]) - 1);
    return (0);
}