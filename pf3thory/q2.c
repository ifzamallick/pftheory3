#include <stdio.h>
#include <stdlib.h>

int **allocateGrid(int n) {
    int **grid = (int **)malloc((size_t)n * sizeof(int *));
    if (grid == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        grid[i] = (int *)malloc((size_t)n * sizeof(int));
        if (grid[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(grid[j]);
            }
            free(grid);
            return NULL;
        }
    }

    return grid;
}

void freeGrid(int **grid, int n) {
    if (grid == NULL) {
        return;
    }
    for (int i = 0; i < n; i++) {
        free(grid[i]);
    }
    free(grid);
}

int countLiveNeighbors(int **grid, int n, int r, int c) {
    int liveNeighbors = 0;

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                if (grid[nr][nc] == 1) {
                    liveNeighbors++;
                }
            }
        }
    }

    return liveNeighbors;
}

void computeNextGeneration(int **currGrid, int **nextGrid, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int neighbors = countLiveNeighbors(currGrid, n, r, c);
            int cell = currGrid[r][c];

            if (cell == 1) {
                if (neighbors == 2 || neighbors == 3) {
                    nextGrid[r][c] = 1;
                } else {
                    nextGrid[r][c] = 0;
                }
            } else {
                if (neighbors == 3) {
                    nextGrid[r][c] = 1;
                } else {
                    nextGrid[r][c] = 0;
                }
            }
        }
    }
}

void copyGrid(int **src, int **dest, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            dest[r][c] = src[r][c];
        }
    }
}

void printGrid(int **grid, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            printf("%d", grid[r][c]);
            if (c < n - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    int n = 0;
    int generations = 0;

    if (fscanf(file, "%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Error: Invalid grid dimension N.\n");
        fclose(file);
        return 1;
    }

    if (fscanf(file, "%d", &generations) != 1 || generations < 0) {
        fprintf(stderr, "Error: Invalid number of generations G.\n");
        fclose(file);
        return 1;
    }

    int **currGrid = allocateGrid(n);
    int **nextGrid = allocateGrid(n);

    if (currGrid == NULL || nextGrid == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        freeGrid(currGrid, n);
        freeGrid(nextGrid, n);
        fclose(file);
        return 1;
    }
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (fscanf(file, "%d", &currGrid[r][c]) != 1 ||
                (currGrid[r][c] != 0 && currGrid[r][c] != 1)) {
                fprintf(stderr, "Error: Invalid cell value in grid.\n");
                freeGrid(currGrid, n);                freeGrid(nextGrid, n);
                fclose(file);
            return 1;
            }
       }
    }
    fclose(file);
    for (int g = 0; g < generations; g++) {
        computeNextGeneration(currGrid, nextGrid, n);
        copyGrid(nextGrid, currGrid, n);
    }

    printGrid(currGrid, n);

    freeGrid(currGrid, n);
    freeGrid(nextGrid, n);

    return 0;
}
