#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#include "connect_four.h"
#include "q_table.h"
#include "agent.h"
#include "constant.h"

#define Q_SIZE 100003

/* =========================
   👤 人类移动
========================= */
void player_move(char board[ROWS][COLS], char player) {
    int col;

    while (1) {
        printf("Spieler %c, Spalte (0-%d): ", player, COLS - 1);

        if (scanf("%d", &col) != 1) {
            printf("Ungueltige Eingabe!\n");
            while (getchar() != '\n');
            continue;
        }

        if (col < 0 || col >= COLS) {
            printf("Ungueltige Spalte!\n");
            continue;
        }

        if (drop_coin(board, col, player)) {
            break;
        } else {
            printf("Spalte voll!\n");
        }
    }
}

/* =========================
   🤖 AI移动（推理模式）
========================= */
int agent_move(char board[ROWS][COLS], QTable *Q, char player) {
    uint64_t state = state_to_hash(board);

    int action = choose_action(state, Q, 0, board); // ❗evaluation mode

    if (action == -1) return -1;

    drop_coin(board, action, player);

    printf("Agent (%c) spielt: %d\n", player, action);

    return action;
}

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];

    int mode;
    printf("1 = Training (AI vs AI)\n2 = Play vs AI\n");
    scanf("%d", &mode);

    /* =========================
       🤖 TRAINING MODE
    ========================= */
    if (mode == 1) {

        QTable *Q1 = create_q_table(Q_SIZE);
        QTable *Q2 = create_q_table(Q_SIZE);

        for (int episode = 0; episode < EPISODES; episode++) {

            initialize_board(board);

            char player = PLAYER1;

            while (1) {

                QTable *Q_current = (player == PLAYER1) ? Q1 : Q2;

                uint64_t state = state_to_hash(board);

                int action = choose_action(state, Q_current, 1, board);

                if (action == -1) break;

                drop_coin(board, action, player);

                char opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;

                int reward = 0;

                if (check_win(board, player)) {
                    reward = 1;
                } else if (check_win(board, opponent)) {
                    reward = -1;
                }

                uint64_t next_state = state_to_hash(board);

                update_q_value(Q_current, state, action, reward, next_state, reward != 0);

                if (reward != 0) break;

                player = opponent;
            }

            if (episode % 500 == 0) {
                printf("Episode %d fertig\n", episode);
            }
        }

        save_q_table(Q1, "q1.dat", NUM_ACTIONS);
        save_q_table(Q2, "q2.dat", NUM_ACTIONS);

        free_q_table(Q1);
        free_q_table(Q2);
    }

    /* =========================
       🎮 HUMAN vs AI MODE
    ========================= */
    else {

        QTable *Q = load_q_table("q1.dat", NUM_ACTIONS);
        if (!Q) {
            Q = create_q_table(Q_SIZE);
        }

        initialize_board(board);

        char current_player = PLAYER1;

        while (1) {

            print_board(board);

            if (current_player == PLAYER1) {
                player_move(board, PLAYER1);
            } else {
                agent_move(board, Q, PLAYER2);
            }

            if (check_win(board, current_player)) {
                print_board(board);
                printf("%c gewinnt!\n", current_player);
                break;
            }

            int valid[COLS], num_moves = 0;
            get_valid_moves(board, valid, &num_moves);

            if (num_moves == 0) {
                printf("Unentschieden!\n");
                break;
            }

            current_player = (current_player == PLAYER1)
                ? PLAYER2
                : PLAYER1;
        }

        free_q_table(Q);
    }

    return 0;
}