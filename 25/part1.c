#include <comp.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>

computer c = {0};
ringbuffer out, in;
char input[1000];

int main(int argc, char** argv) {
    // Initialize to 0
    reset_buffer(&out);
    reset_buffer(&in);
    c.out_buffer = &out;
    c.in_buffer = &in;

    if (argc != 2) {
        printf("Must have 1 arg, the input file name\n");
        return -1;
    }

    FILE* f = fopen(argv[1], "r");
    if (f == NULL){
        printf("Could not open file\n");
        return -2;
    }
    char line[0x8000];
    fgets(line, sizeof(line), f);

    int memlen = 0;
    while (!feof(f)) {
        memlen = parse_memory(line);
        fgets(line, sizeof(line), f);
    }
    reset_memory(&c);
    memdump(&c, memlen);

    for (int i = 0; i < 1000000; i++)
    {
        process(&c);
        int64_t x;
        while(ring_pop(&out, &x)) {
            printf("%c", x);
        }
        fgets(input, sizeof(input), stdin);
        for (int i = 0; i < strlen(input); i++) {
            ring_push(&in, input[i]);
        }
    }

    return 0;
}
