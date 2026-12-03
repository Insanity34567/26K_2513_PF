/*
 * Name:Aman Kumar Panjwani
 * Question 1: Conway's Game of Life
 */

#include <stdio.h>
#include <stdlib.h>

int **allocateGrid(int N) {
    int i;
    int **grid = (int **)malloc(N * sizeof(int *));
    if (grid == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for grid rows.\n");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < N; i++) {
        grid[i] = (int *)malloc(N * sizeof(int));
        if (grid[i] == NULL) {
            fprintf(stderr, "Error: Memory allocation failed for row %d.\n", i);
            exit(EXIT_FAILURE);
        }
    }
    return grid;
}

void freeGrid(int **grid, int N) {
    int i;
    if (grid == NULL) return;
    for (i = 0; i < N; i++) {
        free(grid[i]);
    }
    free(grid);
}

int countLiveNeighbors(int **grid, int N, int row, int col) {
    int dr, dc, r, c;
    int count = 0;

    for (dr = -1; dr <= 1; dr++) {
        for (dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            r = row + dr;
            c = col + dc;
            if (r >= 0 && r < N && c >= 0 && c < N) {
                count += grid[r][c];
            }
        }
    }
    return count;
}

/* Prints the current state of the N x N grid */
void printGrid(int **grid, int N, int generation) {
    int i, j;
    printf("Generation %d:\n", generation);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    FILE *fp;
    int N, G;
    int i, j, gen;
    int **curr_grid, **next_grid, **temp;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", argv[1]);
        return EXIT_FAILURE;
    }

    if (fscanf(fp, "%d %d", &N, &G) != 2 || N <= 0 || G < 0) {
        fprintf(stderr, "Error: Invalid grid dimensions or generation count.\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    curr_grid = allocateGrid(N);
    next_grid = allocateGrid(N);

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (fscanf(fp, "%d", &curr_grid[i][j]) != 1) {
                fprintf(stderr, "Error: Insufficient grid data in file.\n");
                freeGrid(curr_grid, N);
                freeGrid(next_grid, N);
                fclose(fp);
                return EXIT_FAILURE;
            }
        }
    }
    fclose(fp);

    printGrid(curr_grid, N, 0);

    for (gen = 1; gen <= G; gen++) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                int neighbors = countLiveNeighbors(curr_grid, N, i, j);

                if (curr_grid[i][j] == 1) {
                    if (neighbors < 2 || neighbors > 3) {
                        next_grid[i][j] = 0;
                    } else {
                        next_grid[i][j] = 1;
                    }
                } else {
                    /* Dead cell rule */
                    if (neighbors == 3) {
                        next_grid[i][j] = 1; 
                    } else {
                        next_grid[i][j] = 0;
                    }
                }
            }
        }

        temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }

    printGrid(curr_grid, N, G);

    freeGrid(curr_grid, N);
    freeGrid(next_grid, N);

    return EXIT_SUCCESS;
}


