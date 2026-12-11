#ifndef FILE_H
#define FILE_H

#include "grid.h"

#define FILE_ALIVE 'X'
#define FILE_DEAD  '.'

/* Sauvegarde la grille dans le fichier path. 0 si succès, -1 si erreur. */
int saveGrid(Cell **grid, const char *path);

/* Charge une grille depuis path. NULL si le fichier est absent ou invalide. */
Cell **loadGrid(const char *path);

#endif