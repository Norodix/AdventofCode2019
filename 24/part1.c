#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define LINELEN 1000

static int rows=5, cols=5;
static char tilesA[25];
static char tilesB[25];

void print_tiles(char* tiles)
{
    // Top number row
    printf("    ");
    for (int c = 0; c < cols; c++) {
        printf("%c", c/10 ? c/10 + '0' : ' ');
    }
    printf("\n");
    printf("    ");
    for (int c = 0; c < cols; c++) {
        printf("%1d", c%10);
    }
    printf("\n");

    for (int r = 0; r < rows; r++) {
        printf("%3d ", r);
        for (int c = 0; c < cols; c++) {
            char pchar = tiles[r * cols + c];
            printf("%c", pchar);
        }
        printf("\n");
    }
    printf("\n");
}

char get_tile(char* tiles, int r, int c) {
    if (r >= 5) return '.';
    if (c >= 5) return '.';
    if (r < 0) return '.';
    if (c < 0) return '.';
    return tiles[r*cols + c];
}

void evolve(char* from, char* to) {
    memcpy(to, from, sizeof(tilesA));
    for (int i = 0; i < 25; i++) {
        int r = i / cols;
        int c = i % cols;
        int bugs = 0;
        bugs += get_tile(from, r-1, c) == '#';
        bugs += get_tile(from, r, c-1) == '#';
        bugs += get_tile(from, r+1, c) == '#';
        bugs += get_tile(from, r, c+1) == '#';
        // printf("%d has %d bug neighbors\n", i, bugs);
        if (to[i] == '#') {
            // A bug dies unless there is exactly one bug adjacent to it.
            if (bugs != 1) to[i] = '.';
        }
        else {
            // An empty space becomes infested with a bug if exactly one or two bugs are adjacent to it.
            if (bugs == 1 || bugs == 2) to[i] = '#';
        }
    }
}

uint64_t get_rating(char* tiles) {
    uint64_t ret = 0;
    for (int i = 0; i < 25; i++) {
        ret |= (tiles[i] == '#') << i;
    }
    return ret;
}

int main(int argc, char** argv) {
    char line[LINELEN];
    if (argc != 2) {
        printf("Must have 1 arg, the input file name\n");
        return -1;
    }

    FILE* f = fopen(argv[1], "r");
    if (f == NULL){
        printf("Could not open file\n");
        return -2;
    }

    int lines = 0;
    fgets(line, LINELEN, f);
    while (!feof(f)) {
        for (int i = 0; i < cols; i++) {
            tilesA[lines * cols + i] = line[i];
            tilesB[lines * cols + i] = line[i];
        };
        lines++;
        fgets(line, LINELEN, f);
    }
    print_tiles(tilesA);

    for(int i = 0; i < 1000; i++) {
        evolve(tilesA, tilesB);
        printf("%ld\n", get_rating(tilesB));
        // print_tiles(tilesB);
        evolve(tilesB, tilesA);
        // print_tiles(tilesA);
        printf("%ld\n", get_rating(tilesA));
    }

    return 0;
}

