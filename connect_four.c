#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "connect_four.h"


/*  
Funktion zum Initialisieren des Spielfelds durch Setzen aller Positionen auf EMPTY
Parameter:
- board: 2D-Array, das das Connect-4-Spielfeld darstellt 
*/
void initialize_board(char board[ROWS][COLS]) {
    /* Tipp: Verwende eine Schleife, um alle Positionen im Array `board` auf `EMPTY` zu setzen.
       Durchlaufe Zeilen und Spalten und setze jeden Eintrag auf EMPTY. */
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            board[row][col] = EMPTY;
        }
    }
}

/*  
Funktion zum Drucken des aktuellen Zustands des Spielfelds
Parameter:
- board: 2D-Array, das das Connect-4-Spielfeld darstellt 
*/
void print_board(char board[ROWS][COLS]) {
    /* Tipp: Nutze zwei verschachtelte Schleifen, um das gesamte Spielfeld zu durchlaufen.
       Gib jeden Zellenwert einzeln aus und füge am Ende jeder Zeile einen Zeilenumbruch ein. */
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            printf("%c ", board[row][col]);
        }
        printf("\n");
    }

    // 打印列号（加分点）
    for (int col = 0; col < COLS; col++) {
        printf("%d ", col);
    }
    printf("\n");
    
}

/*  
Funktion zum Einwerfen eines Spielsteins in eine Spalte
Parameter:
- board: 2D-Array, das das Connect-4-Spielfeld darstellt
- col: Index der Spalte, in die der Stein fallen soll
- coin: Der Stein, der den Spieler repräsentiert (PLAYER1 oder PLAYER2)
Rückgabewert: 1, wenn der Stein erfolgreich eingeworfen wurde, 0, wenn die Spalte voll ist 
*/
int drop_coin(char board[ROWS][COLS], int col, char coin) {
    /* Tipp: Beginne mit der untersten Zeile und prüfe, ob die Zelle leer ist. */
    /* Wenn sie leer ist, setze dort den Spielstein und gib 1 zurück. */
    /* Wenn die Spalte voll ist, gib 0 zurück. */
    for (int row = ROWS - 1; row >= 0; row--) {
        if (board[row][col] == EMPTY) {
            board[row][col] = coin;
            return 1;
        }
    }
    return 0;
}

/*  
Funktion zum Überprüfen, ob vier aufeinanderfolgende Spielsteine in einer bestimmten Richtung vorhanden sind
Parameter:
- board: 2D-Array, das das Connect-4-Spielfeld darstellt
- coin: Der Spielstein, der den Spieler repräsentiert (PLAYER1 oder PLAYER2)
- row, col: Startposition, von der aus geprüft wird
- dir_row, dir_col: Richtung zum Prüfen (z.B. horizontal, vertikal, diagonal)
Rückgabewert: 1, wenn vier aufeinanderfolgende Steine gefunden werden, sonst 0 
*/
int check_direction(char board[ROWS][COLS], char coin, int row, int col, int dir_row, int dir_col) {
    /* Tipp: Nutze eine Schleife, um vier Zellen in der angegebenen Richtung zu prüfen. */
    /* Berechne die Positionen mit `dir_row` und `dir_col` und prüfe, ob jede Zelle das Symbol `coin` enthält. */
    /* Gib 1 zurück, wenn vier gleiche Spielsteine gefunden wurden, andernfalls 0. */
    for (int i = 0; i < 4; i++) {
        int r = row + i * dir_row;
        int c = col + i * dir_col;

        // 越界检查
        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
            return 0;
        }

        if (board[r][c] != coin) {
            return 0;
        }
    }
    return 1;
}

/*  
Funktion zum Überprüfen, ob der aktuelle Spieler das Spiel gewonnen hat
Parameter:
- board: 2D-Array, das das Connect-4-Spielfeld darstellt
- coin: Der Spielstein, der den Spieler repräsentiert (PLAYER1 oder PLAYER2)
Rückgabewert: 1, wenn der Spieler gewonnen hat, sonst 0 
*/
int check_win(char board[ROWS][COLS], char coin) {
    /* Tipp: Durchlaufe das Spielfeld und verwende `check_direction`, um in alle möglichen Richtungen
      (horizontal, vertikal, diagonal) zu prüfen, ob es eine Vier-in-einer-Reihe-Kombination gibt. */
    /* Gib 1 zurück, wenn der Spieler gewonnen hat, andernfalls 0. */
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {

            if (board[row][col] == coin) {

                // → 横向
                if (check_direction(board, coin, row, col, 0, 1)) return 1;

                // ↓ 纵向
                if (check_direction(board, coin, row, col, 1, 0)) return 1;

                // ↘ 对角线
                if (check_direction(board, coin, row, col, 1, 1)) return 1;

                // ↗ 对角线
                if (check_direction(board, coin, row, col, -1, 1)) return 1;
            }
        }
    }
    return 0;
}

/*  
Funktion zur Bestimmung gültiger Züge (Spalten, in die ein Stein fallen kann)
Parameter:
- board: 2D-Array, das das Connect-4-Spielfeld darstellt
- valid_moves: Ein Array der Größe COLS, wobei 1 einen gültigen Zug und 0 einen ungültigen Zug angibt 
*/
void get_valid_moves(char board[ROWS][COLS], int valid_moves[COLS], int *num_moves)
{
    *num_moves = 0;

    for (int col = 0; col < COLS; col++) {
        if (board[0][col] == EMPTY) {
            valid_moves[*num_moves] = col;
            (*num_moves)++;
        }
    }
}


/*  
Funktion zur Kodierung des aktuellen Boardstatus in eine 64-Bit-Ganzzahl (Hash)
Parameter:
- board: 2D-Array, das das Connect-4-Board darstellt
Rückgabe: eine 64-Bit-Ganzzahl, die den aktuellen Board-Status repräsentiert 
*/
uint64_t state_to_hash(char board[ROWS][COLS]) {
    uint64_t player1_bits = 0; /* Bitboard für Spieler 1 Positionen */
    uint64_t player2_bits = 0; /* Bitboard für Spieler 2 Positionen */
    int row, col;
    /* Schleife durch jede Zelle in der Karte */
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            int bit_position = col * ROWS + row; /* Berechnung der Bitposition auf der Grundlage der Spalten-Hauptreihenfolge */
            char cell = board[row][col]; /* Ermittelt den Wert der aktuellen Zelle */
            if (cell == PLAYER1) {
                player1_bits |= ((uint64_t)1 << bit_position); /* Setzen Sie das Bit, wenn die Zelle zu Spieler 1 gehört */
            } else if (cell == PLAYER2) {
                player2_bits |= ((uint64_t)1 << bit_position); /* Setzen Sie das Bit, wenn die Zelle zu Spieler 2 gehört */
            }
        }
    }
    /* Kombiniere die beiden Bitboards, indem du die Bits von Spieler 1 verschiebst und mit den Bits von Spieler 2 verknüpfst */
    return (player1_bits << (ROWS * COLS)) | player2_bits;
}

/*  
Funktion zur Dekodierung eines Hashes (64-Bit-Integer) zurück in den Board-Status
Parameter:
- hash: eine 64-Bit-Ganzzahl, die den Board-Status repräsentiert
- board: 2D-Array zum Speichern des dekodierten Board-Status 
*/
void hash_to_state(uint64_t hash, char board[ROWS][COLS]) {
    uint64_t player1_bits = hash >> (ROWS * COLS); /* Obere Bits für Spieler 1 */
    uint64_t player2_bits = hash & (((uint64_t)1 << (ROWS * COLS)) - 1); /* Untere Bits für Spieler 2 */
    int row, col;
    /* Schleife durch jede Zelle in der Karte */
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            int bit_position = col * ROWS + row; /* Berechnung der Bitposition auf der Grundlage der Spalten-Hauptreihenfolge */
            /* Das Setzen der Zelle hängt davon ab, welches Bit auf der Bittafel des Spielers das gesetzte Bit enthält */
            if (player1_bits & ((uint64_t)1 << bit_position)) {
                board[row][col] = PLAYER1;
            } else if (player2_bits & ((uint64_t)1 << bit_position)) {
                board[row][col] = PLAYER2;
            } else {
                board[row][col] = EMPTY; /* Setzen Sie die Zelle auf leer, wenn das Bit in keiner der beiden Bitkarten gesetzt ist */
            }
        }
    }
}
