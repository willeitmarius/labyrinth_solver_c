#include <stdio.h>                                  // für printf() etc.
#include <string.h>                                 //für strcpy()
#include <stdlib.h>                                 //für exit()

#define MAX_GRID_SIZE 100                           // Maximale Größe des Labyrinths/Gitters

struct Maze {                                       //Struktur für das Labyrinth
    char grid[MAX_GRID_SIZE][MAX_GRID_SIZE];       //2D-Array (Gitter) (Maximalgröße 100x100)
    int height;                                     //tatsächliche Höhe des Labyrinths 
    int width;                                      //tatsächliche Breite des Labyrinths
    int startRow;                                   // Startzeile
    int startCol;                                   // Startspalte
    int endRow;                                     // Endzeile
    int endCol;                                     // Endspalte
};

void printMaze(struct Maze *maze) {                 // Labyrinth Zeichen für Zeichen ausgeben (Pointer: keine Kopie)
    for (int row = 0; row < maze->height; row++) {  // äußere Schleife: jede Zeile
        for (int col = 0; col < maze->width; col++) {   // innere Schleife: jede Spalte dieser Zeile
            printf("%c", maze->grid[row][col]);     // ein einzelnes Zeichen drucken
        }
        printf("\n");                               // Zeile fertig -> Zeilenumbruch
    }
}

void validateMaze(struct Maze *maze) {                  // sucht S und E und merkt sich ihre Position prüft zudem auf ungültige Zeichen
    int startCount = 0;                                        // Zähler für Startpositionen
    int endCount = 0;                                          // Zähler für Endpositionen

    for (int row = 0; row < maze->height; row++) {      // jede Zeile
        for (int col = 0; col < maze->width; col++) {   // jede Spalte
            if (maze->grid[row][col] == 'S') {         // Feld ist der Start?
                maze->startRow = row;                   // Zeile von S merken
                maze->startCol = col;                   // Spalte von S merken
                startCount++;                           // S gezählt (muss genau 1 sein)
            }
            if (maze->grid[row][col] == 'E') {         // Feld ist das Ende?
                maze->endRow = row;                     // Zeile von E merken
                maze->endCol = col;                     // Spalte von E merken
                endCount++;                             // E gezählt (muss genau 1 sein)
            }
            if (maze->grid[row][col] != 'S' && maze->grid[row][col] != 'E' && maze->grid[row][col] != '#' && maze->grid[row][col] != '.') { // Feld ist kein gültiges Zeichen?
                printf("Error: Invalid character '%c' in maze at position (%d, %d).\n", maze->grid[row][col], row, col); //Fehler ausgeben
                exit(1);                                // Programm beenden, wenn ungültiges Zeichen gefunden wurde
            }
        }
    }
    if (startCount != 1 || endCount != 1) {             // Prüfen, ob genau ein Start und ein Ende gefunden wurde
        printf("Error: Maze must contain exactly one start (S) and one end (E).\n");        //Error ausgeben
        exit(1);                                        // Programm beenden, wenn nicht
    }
}



int main(int argc, char *argv[]){

    struct Maze maze; // Erstellen einer Instanz der Struktur Maze
    maze.height = 10; // Beispielhöhe
    maze.width = 10;  // Beispielbreite

        
    strcpy(maze.grid[0], "##########");                                     // Labyrinth Zeile für Zeile befüllen (S = Eingang (Start), E = Ausgang (End))
    strcpy(maze.grid[1], "S...#....#");
    strcpy(maze.grid[2], "#.#.#.##.#");
    strcpy(maze.grid[3], "#.#...#..#");
    strcpy(maze.grid[4], "#.#####.##");
    strcpy(maze.grid[5], "#.....#..#");
    strcpy(maze.grid[6], "###.#.##.#");
    strcpy(maze.grid[7], "#...#....#");
    strcpy(maze.grid[8], "#.###.##.E");
    strcpy(maze.grid[9], "##########");


        
    printMaze(&maze);                                                       // Labyrinth Zeile für Zeile ausgeben

    validateMaze(&maze);                                                    // S und E suchen
    printf("Start: %d/%d\n", maze.startRow, maze.startCol);                // Position von S ausgeben
    printf("End: %d/%d\n", maze.endRow, maze.endCol);                      // Position von E ausgeben


    return 0;

    
}