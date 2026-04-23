#ifndef CONSTANT_H
#define CONSTANT_H

/* Lernrate für den Q-Learning-Algorithmus, beeinflusst, wie stark neue Informationen vorhandene Q-Werte überschreiben */
#define ALPHA 0.2

/* Diskontfaktor, der zukünftige Belohnungen gewichtet, hohe Werte legen mehr Gewicht auf langfristige Belohnungen */
#define GAMMA 0.99

/* Explorationswahrscheinlichkeit für das ε-greedy-Verfahren, bestimmt, wie oft der Agent zufällig statt optimal handelt */
#define EPSILON 0.25

/* Anzahl der Trainings-Episoden, die der Agent durchläuft, um das Spiel zu lernen */
#define EPISODES 10000000

/* Intervall (in Episoden) für die Evaluierung des Agenten während des Trainings */
#define EVAL_STEPS 10000

/* Belohnung für den Gewinn des Spiels */
#define WIN_REWARD 1

/* Bestrafung für das Verlieren des Spiels */
#define LOSE_REWARD -1

/* Belohnung für ein Unentschieden */
#define DRAW_REWARD 0

/* Dimensionen des Spielfelds */
#define ROWS 4   /* Anzahl der Zeilen im Spielfeld */
#define COLS 5   /* Anzahl der Spalten im Spielfeld */

/* Symbole zur Darstellung des Spielfelds */
#define EMPTY '.'      /* Symbol für eine leere Zelle im Spielfeld */
#define PLAYER1 'X'    /* Symbol für den Spielstein von Spieler 1 */
#define PLAYER2 'O'    /* Symbol für den Spielstein von Spieler 2 */

/* Anzahl der möglichen Aktionen, die der Agent in einem Zustand ausführen kann */
#define NUM_ACTIONS 5

/* Initiale Größe der Q-Tabelle (2147483647 (2^31 - 1) für 32-Bit-Systeme) */
#define INITIAL_TABLE_SIZE 2147483647  

/* Skalierungsfaktor zur Anpassung der Tabellengröße, falls gewünscht */
#define TABLE_FACTOR 1

#endif
