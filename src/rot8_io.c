#include "rot8/rot8_io.h"

#include <stdio.h>
#include <string.h>

#include "rot8/rot8.h"

void rot8_out_io(rot8_iter *it) {
    // putchar(out(it));
    printf("%d\n", rot8_out(it));
}
void rot8_inp_io(rot8_iter *it) {
    int n;
    scanf("%d", &n);
    rot8_inp(it, n);
}

void read_tape(const char *filename, char *tape) {
    char *tail = tape;

    FILE *fp = fopen(filename, "r");

    int get;  // Attention, the return value of fgetc's type is int!!!
	      // On ARM, char <=> unsigned char,if "char get",EOF(-1) will
	      // assign 255 to "get",making the comparison always TRUE
    while ((get = fgetc(fp)) != EOF) {
	if (strchr("><+-[].,", get) != NULL) {
	    *tail = get;
	    tail++;
	}
    }
    fclose(fp);
    *tail = '\0';
}
