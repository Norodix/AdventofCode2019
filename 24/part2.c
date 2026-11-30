#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define LINELEN 1000

static const int rows=5, cols=5, layers=401;
#define rows (5)
#define cols (5)
#define layers (401)
static char tilesA[rows*cols*layers];
static char tilesB[rows*cols*layers];

void print_tiles(char* tiles, int layer)
{
    printf("Layer %d\n", layer);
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
            int index = layer * rows * cols + r * cols + c;
            char pchar = tiles[index];
            printf("%c", pchar);
        }
        printf("\n");
    }
    printf("\n");
}

// dir determines which direction this tile is from the inspected one
int get_bug_count_edge(char* tiles, int layer, char dir) {
    int bugs = 0;
    if (layer < 0 || layer>= layers) {
        // printf("Error, layer out of bounds: %d\n", layer);
        return 0;
    }
    else if (dir == 'l') {
        // count right edge
        for (int i = 0; i < 5; i++) {
            int index = rows*cols*layer + i*cols + 4;
            bugs += tiles[index] == '#' ? 1 : 0;
        }
    }
    else if (dir == 'r') {
        // count left edge
        for (int i = 0; i < 5; i++) {
            int index = rows*cols*layer + i*cols;
            bugs += tiles[index] == '#' ? 1 : 0;
        }
    }
    else if (dir == 'u') {
        // count bottom edge
        for (int i = 0; i < 5; i++) {
            int index = rows*cols*layer + 4*cols + i;
            bugs += tiles[index] == '#' ? 1 : 0;
        }
    }
    else if (dir == 'd') {
        // count top edge
        for (int i = 0; i < 5; i++) {
            int index = rows*cols*layer + i;
            bugs += tiles[index] == '#' ? 1 : 0;
        }
    }
    else {
        printf("Invalid direction: %c\n", dir);
        exit(-1);
    }
    return bugs;
}

// dir determines which direction this tile is from the inspected one
int get_bug_count(char* tiles, int r, int c, int layer, char dir) {
    if (layer < 0 || layer>= layers) {
        // printf("Error, layer out of bounds: %d\n", layer);
        return 0;
    }
    if (r >= 5) {
        return get_bug_count(tiles, 3, 2, layer-1, dir);
    }
    if (c >= 5) {
        return get_bug_count(tiles, 2, 3, layer-1, dir);
    }
    if (r < 0) {
        return get_bug_count(tiles, 1, 2, layer-1, dir);
    }
    if (c < 0) {
        return get_bug_count(tiles, 2, 1, layer-1, dir);
    }
    if (c==2 && r==2) {
        return get_bug_count_edge(tiles, layer+1, dir);
    }
    int index = layer * rows * cols + r * cols + c;
    return tiles[index] == '#' ? 1 : 0;
}

void evolve(char* from, char* to) {
    memcpy(to, from, sizeof(tilesA));
    for (int i = 0; i < rows*cols*layers; i++) {
        int l = i / (rows*cols);
        int r = (i%(rows*cols)) / cols;
        int c = i % cols;
        if (r == 2 && c == 2) continue; // doesn't make sense to eveolve center (recursive) tiles individually
        int bugs = 0;
        bugs += get_bug_count(from, r-1, c, l, 'u');
        bugs += get_bug_count(from, r+1, c, l, 'd');
        bugs += get_bug_count(from, r, c-1, l, 'l');
        bugs += get_bug_count(from, r, c+1, l, 'r');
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
    memset(tilesA, '.', sizeof(tilesA));
    memset(tilesB, '.', sizeof(tilesB));
    while (!feof(f)) {
        for (int i = 0; i < cols; i++) {
            int index = (layers/2) * rows * cols + lines * cols + i;
            tilesA[index] = line[i];
            tilesB[index] = line[i];
        };
        lines++;
        fgets(line, LINELEN, f);
    }
    print_tiles(tilesA, layers/2);

    int minutes = 0;

    for(int i = 0; i < 100; i++) {
        minutes++;
        evolve(tilesA, tilesB);
        minutes++;
        evolve(tilesB, tilesA);
    }

    uint64_t total_bugs = 0;
    for(int i = 0; i < sizeof(tilesA); i++) {
        total_bugs += (tilesA[i] == '#') ? 1 : 0;
    }
    printf("Total bugs at the end: %ld\n", total_bugs);

    return 0;
}

