/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "file.h"

/* Lit un mot au clavier (une ligne). 0 si succès, -1 sinon. */
static int readWord(const char *question, char *buffer, size_t size)
{
    printf("%s", question);
    if (fgets(buffer, (int) size, stdin) == NULL)
        return -1;
    buffer[strcspn(buffer, "\r\n")] = '\0';
    return buffer[0] == '\0' ? -1 : 0;
}

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 3: {
                char name[128];
                char path[256];
                if (readWord("Nom de la sauvegarde : ", name, sizeof(name)) != 0) {
                    printf("Saisie invalide.\n");
                    break;
                }
                snprintf(path, sizeof(path), "saves/%s.txt", name);
                if (saveGrid(grid, path) == 0)
                    printf("Grille sauvegardée dans %s\n", path);
                else
                    printf("Erreur : impossible de sauvegarder dans %s\n", path);
                break;
            }
            case 4: {
                char path[256];
                if (readWord("Chemin du fichier : ", path, sizeof(path)) != 0) {
                    printf("Saisie invalide.\n");
                    break;
                }
                Cell **loaded = loadGrid(path);
                if (loaded == NULL) {
                    printf("Erreur : fichier absent ou invalide, grille conservée.\n");
                    break;
                }
                freeGrid(grid);
                grid = loaded;
                generation = 0;
                printGrid(grid, generation);
                break;
            }
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}