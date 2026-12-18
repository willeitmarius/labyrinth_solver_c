#include <stdio.h>
#include <string.h>

#define MAX_GRID_SIZE 100

struct Maze {                                       //Struktur für das Labyrinth
    char grid[MAX_GRID_SIZE][MAX_GRID_SIZE];       //2D-Array (Gitter) (Maximalgröße 100x100)
    int height;                                     //tatsächliche Höhe des Labyrinths 
    int width;                                      //tatsächliche Breite des Labyrinths
};

void printMaze(struct Maze *maze) {                 // Labyrinth Zeichen für Zeichen ausgeben (Pointer: keine Kopie)
    for (int row = 0; row < maze->height; row++) {  // äußere Schleife: jede Zeile
        for (int col = 0; col < maze->width; col++) {   // innere Schleife: jede Spalte dieser Zeile
            printf("%c", maze->grid[row][col]);     // ein einzelnes Zeichen drucken
        }
        printf("\n");                               // Zeile fertig -> Zeilenumbruch
    }
}



int main(int argc, char *argv[]){

    struct Maze maze; // Erstellen einer Instanz der Struktur Maze
    maze.height = 10; // Beispielhöhe
    maze.width = 10;  // Beispielbreite

        // Labyrinth Zeile für Zeile befüllen (S = Eingang, Z = Ausgang)
    strcpy(maze.grid[0], "##########");
    strcpy(maze.grid[1], "S...#....#");
    strcpy(maze.grid[2], "#.#.#.##.#");
    strcpy(maze.grid[3], "#.#...#..#");
    strcpy(maze.grid[4], "#.#####.##");
    strcpy(maze.grid[5], "#.....#..#");
    strcpy(maze.grid[6], "###.#.##.#");
    strcpy(maze.grid[7], "#...#....#");
    strcpy(maze.grid[8], "#.###.##.Z");
    strcpy(maze.grid[9], "##########");


        // Labyrinth Zeile für Zeile ausgeben
    printMaze(&maze);


    return 0;

    
}