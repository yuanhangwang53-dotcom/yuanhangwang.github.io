#ifndef CONNECTFOUR_H
#define CONNECTFOUR_H

#include "constant.h"

void initialize_board(char board[ROWS][COLS]);
void print_board(char board[ROWS][COLS]);
int drop_coin(char board[ROWS][COLS], int col, char coin);
int check_win(char board[ROWS][COLS], char coin);
int check_direction(char board[ROWS][COLS], char coin, int row, int col, int dir_row, int dir_col);
void get_valid_moves(char board[ROWS][COLS], int valid_moves[COLS], int *num_moves);
uint64_t state_to_hash(char board[ROWS][COLS]);
void hash_to_state(uint64_t hash, char board[ROWS][COLS]);

#endif 