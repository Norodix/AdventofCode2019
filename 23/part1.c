#include <comp.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>

#define NUM_COMP 50
#define EMPTY_PACKET (-1)
computer c[NUM_COMP] = {0};
ringbuffer out[NUM_COMP], in[NUM_COMP];

int main(int argc, char** argv) {
    // Initialize to 0
    for (int i = 0; i < NUM_COMP; i++) {
        reset_buffer(&out[i]);
        reset_buffer(&in[i]);
        c[i].out_buffer = &out[i];
        c[i].in_buffer = &in[i];
        ring_push(&in[i], i); // add network address
    }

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

    for (int i = 0; i < NUM_COMP; i++) {
        reset_memory(&c[i]);
        ring_push(&in[i], -1);
    }

    int64_t natx, naty;
    int64_t last_seedy=-1;
    for (int j = 0; j < 1000; j++) {
        int idle = 1; // assume idle unless proven otherwise
        for (int i = 0; i < NUM_COMP; i++) {
            process(&c[i]);
            if (is_ring_empty(&in[i])) {
                // printf("No packet for %d\n", i);
                ring_push(&in[i], EMPTY_PACKET);
            }
            int64_t addr, x, y;
            if(ring_pop(&out[i], &addr)) {
                ring_pop(&out[i], &x);
                ring_pop(&out[i], &y);
                idle = 0; // sending something, not idle
                printf("%2d -> %2ld (%ld, %ld)\n", i, addr, x, y);

                if (addr == 255) {
                    natx = x;
                    naty = y;
                }
                else if(addr >= 50 || addr < 0) {
                    printf("Unexpected address found\n");
                    return -1;
                }
                else {
                    ring_push(&in[addr], x);
                    ring_push(&in[addr], y);
                }
            }
            // else printf("No output from %d\n", i);
        }
        if (idle) {
            printf("Seeding (%ld, %ld)\n", natx, naty);
            ring_push(&in[0], natx);
            ring_push(&in[0], naty);
            if (last_seedy == naty) {
                printf("Repeating seed: %ld\n", naty);
                return 0;
            }
            last_seedy = naty;
        }
    }

    return 0;
}
