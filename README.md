# Labyrinth-Solver in C

Projekt im Fach *Strukturierte Programmierung* (FH Vorarlberg, WS 26/27).

Das Programm liest ein Labyrinth ein und sucht einen Weg vom Start zum Ziel.
Verglichen werden die Suchverfahren **Tiefensuche (DFS)** und **Breitensuche (BFS)**,
optional auch Dijkstra und A*. Verglichen werden Weglänge, untersuchte Felder und Laufzeit.

## Labyrinth-Format
| Zeichen | Bedeutung |
|---|---|
| `#` | Wand |
| `.` | freies Feld |
| `S` | Start |
| `E` | Ziel/End |

In der Ausgabe: `o` = untersuchtes Feld, `*` = gefundener Weg.

## Kompilieren und starten
    gcc main.c -o main
    ./main

## Organisation
- Lerntagebuch: siehe Wiki
- Aufgabenplanung: GitHub Project (Kanban-Board)
