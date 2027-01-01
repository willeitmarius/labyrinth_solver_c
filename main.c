#include <stdio.h>                                  // für printf() etc.
#include <string.h>                                 //für strcpy()
#include <stdlib.h>                                 //für exit()

#define MAX_GRID_SIZE 100                           // Maximale Größe des Labyrinths/Gitters
#define MAX_STACK_SIZE (MAX_GRID_SIZE * MAX_GRID_SIZE)   // Platz für jedes Feld des Labyrinths

struct Position {                                      // Struktur für Positionen im Labyrinth
    int row;                                       // Zeilenindex
    int col;                                       // Spaltenindex
};

struct Stack {                                         // Struktur für den Stack
    struct Position positions[MAX_STACK_SIZE];   // Array von Positionen
    int count;     // Anzahl der Positionen, die gerade im Stack liegen
};

struct Maze {                                       //Struktur für das Labyrinth
    char grid[MAX_GRID_SIZE][MAX_GRID_SIZE];       //2D-Array (Gitter) (Maximalgröße 100x100)
    int height;                                     //tatsächliche Höhe des Labyrinths 
    int width;                                      //tatsächliche Breite des Labyrinths
    int startRow;                                   // Startzeile
    int startCol;                                   // Startspalte
    int endRow;                                     // Endzeile
    int endCol;                                     // Endspalte
};

struct Result {                     // Ergebnis einer Suche
    int found;                      // 1 = Weg gefunden, 0 = unlösbar
    int pathLength;                 // Anzahl Schritte von S bis E
    int visitedCount;               // Anzahl untersuchter Felder
    struct Maze markedMaze;         // Kopie des Labyrinths mit X (Weg) und o (untersucht)
};

void printMaze(struct Maze *maze) {                 // Labyrinth Zeichen für Zeichen ausgeben (Pointer: keine Kopie)
    for (int row = 0; row < maze->height; row++) {  // äußere Schleife: jede Zeile
        for (int col = 0; col < maze->width; col++) {   // innere Schleife: jede Spalte dieser Zeile
            printf("%c", maze->grid[row][col]);     // ein einzelnes Zeichen drucken
        }
        printf("\n");                               // Zeile fertig -> Zeilenumbruch
    }
}

void printResult(struct Result *result) {       // Ergebnis einer Suche ausgeben
    printMaze(&result->markedMaze);             // markiertes Labyrinth zeigen
    if (result->found) {
        printf("Path length: %d\n", result->pathLength);
    } else {
        printf("Maze is unsolvable\n");
    }
    printf("Visited cells: %d\n", result->visitedCount);
}

int validateMaze(struct Maze *maze) {                  // sucht S und E und merkt sich ihre Position prüft zudem auf ungültige Zeichen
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
                return 0;                                // Programm beenden, wenn ungültiges Zeichen gefunden wurde
            }
        }
    }
    if (startCount != 1 || endCount != 1) {             // Prüfen, ob genau ein Start und ein Ende gefunden wurde
        printf("Error: Maze must contain exactly one start (S) and one end (E).\n");        //Error ausgeben
        return 0;                                        // Programm beenden, wenn nicht
    }
    return 1; // Maze ist gültig
}


void initStack(struct Stack *stack) {       // Stack leer starten
    stack->count = 0;                       // sonst steht hier ein Zufallswert
}

int isEmpty(struct Stack *stack) {          // 1 = leer, 0 = nicht leer
    return stack->count == 0;
}

void push(struct Stack *stack, struct Position position) {  // Feld merken
    stack->positions[stack->count] = position;  // auf den ersten freien Platz legen
    stack->count++;                             // jetzt liegt eins mehr drauf
}

struct Position pop(struct Stack *stack) {  // oberstes Feld holen (vorher isEmpty prüfen!)
    stack->count--;                         // eins weniger
    return stack->positions[stack->count];  // das war das oberste Feld
}


void solveDfs(struct Maze *maze, struct Result *result) {     // Tiefensuche, Ergebnis landet in result
    int visited[MAX_GRID_SIZE][MAX_GRID_SIZE] = {0};         // 0 = neu, 1 = besucht
    struct Position previous[MAX_GRID_SIZE][MAX_GRID_SIZE];  // von welchem Feld kam ich hierher?

    int rowStep[4] = {-1, 0, 1, 0};         // Schritte: oben, rechts, unten, links
    int colStep[4] = {0, 1, 0, -1};

    result->found = 0;                      // Formular vorbereiten: noch nichts gefunden
    result->pathLength = 0;
    result->visitedCount = 0;
    result->markedMaze = *maze;             // Kopie des Labyrinths zum Markieren

    struct Stack stack;                     // Merkliste anlegen
    initStack(&stack);                      // leer starten

    struct Position start = {maze->startRow, maze->startCol};   // Position von S
    visited[start.row][start.col] = 1;      // Start gilt als besucht
    push(&stack, start);                    // Start ist das erste Feld auf der Merkliste

    while (!isEmpty(&stack)) {              // solange noch Felder zu prüfen sind
        struct Position current = pop(&stack);      // oberstes Feld holen
        result->visitedCount++;                     // ein Feld mehr untersucht

        if (current.row == maze->endRow && current.col == maze->endCol) {   // ist es E?
            result->found = 1;                      // Weg gefunden
            struct Position step = current;         // bei E anfangen und rückwärts gehen
            while (step.row != start.row || step.col != start.col) {        // bis wir bei S sind
                if (maze->grid[step.row][step.col] == '.') {                // E nicht übermalen
                    result->markedMaze.grid[step.row][step.col] = 'X';      // Feld gehört zum Weg
                }
                result->pathLength++;                   // ein Schritt mehr
                step = previous[step.row][step.col];    // ein Feld zurück
            }
            return;                         // Suche fertig
        }

        if (maze->grid[current.row][current.col] == '.') {                  // S nicht übermalen
            result->markedMaze.grid[current.row][current.col] = 'O';        // Feld wurde untersucht
        }

        for (int i = 0; i < 4; i++) {       // alle 4 Nachbarn ansehen
            struct Position next = {current.row + rowStep[i], current.col + colStep[i]};

            if (next.row < 0 || next.row >= maze->height || next.col < 0 || next.col >= maze->width) {
                continue;                   // außerhalb des Labyrinths: überspringen
            }
            if (maze->grid[next.row][next.col] == '#' || visited[next.row][next.col]) {
                continue;                   // Wand oder schon besucht: überspringen
            }

            visited[next.row][next.col] = 1;            // als besucht merken
            previous[next.row][next.col] = current;     // next wurde von current aus entdeckt
            push(&stack, next);                         // auf die Merkliste legen
        }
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
    
    if (!validateMaze(&maze)) {     // ! heißt "nicht": wenn nicht gültig
        return 1;                   // Programm mit Fehler beenden
    }                                                    // S und E suchen
    printf("Start: %d/%d\n", maze.startRow, maze.startCol);                // Position von S ausgeben
    printf("End: %d/%d\n", maze.endRow, maze.endCol); 
    
    
    struct Result dfsResult;                // leeres Formular für die Tiefensuche
    solveDfs(&maze, &dfsResult);            // Suche füllt es aus
    printf("\nDFS:\n");
    printResult(&dfsResult);                // Ergebnis anzeigen
    
    return 0;
}  