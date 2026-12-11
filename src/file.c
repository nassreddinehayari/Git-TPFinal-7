#include <stdio.h>
#include <string.h>
#include "file.h"

int saveGrid(Cell **grid, const char *path)
{
    if (grid == NULL || path == NULL)
        return -1;
    FILE *f = fopen(path, "w");
    if (f == NULL)
        return -1;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++)
            fputc(grid[i][j].status == ALIVE ? FILE_ALIVE : FILE_DEAD, f);
        fputc('\n', f);
    }
    if (fclose(f) != 0)
        return -1;
    return 0;
}

Cell **loadGrid(const char *path)
{
    if (path == NULL)
        return NULL;
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return NULL;
    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(f);
        return NULL;
    }
    char line[GRID_SIZE + 3];
    for (int i = 0; i < GRID_SIZE; i++) {
        if (fgets(line, sizeof(line), f) == NULL)
            goto invalid;
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) != GRID_SIZE)
            goto invalid;
        for (int j = 0; j < GRID_SIZE; j++) {
            if (line[j] == FILE_ALIVE)
                grid[i][j].status = ALIVE;
            else if (line[j] == FILE_DEAD)
                grid[i][j].status = DEAD;
            else
                goto invalid;
        }
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (line[strspn(line, "\r\n")] != '\0')
            goto invalid;
    }
    fclose(f);
    return grid;

invalid:
    fclose(f);
    freeGrid(grid);
    return NULL;
}