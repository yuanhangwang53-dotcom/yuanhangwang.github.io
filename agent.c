#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <float.h>
#include "connect_four.h"
#include "agent.h"
#include "q_table.h"

/* 
Funktion zur Auswahl einer Aktion für den Agenten, basierend auf dem aktuellen Zustand und der Q-Tabelle
Parameter:
- state: Der aktuelle Zustand des Spiels (gehashtes Board-Layout)
- table: Die Q-Tabelle, die die Werte der Zustand-Aktion-Paare speichert
- train: Flag, das anzeigt, ob der Agent trainiert wird (1 für Training, 0 für Evaluation)
- board: Der aktuelle Zustand des Connect-4-Boards
Rückgabewert: Die vom Agenten gewählte Aktion (Spaltenindex zum Einwerfen des Steins) 
*/
int choose_action(uint64_t state, QTable *table, int train, char board[ROWS][COLS]) {
    /* Tipp: Verwende `get_valid_moves`, um ein Array mit gültigen Zügen für das aktuelle Board zu füllen.*/

    /* Implementiere die epsilon-greedy Strategie:
       Tipp: Verwende eine Zufallszahl und vergleiche sie mit `EPSILON`, um zu entscheiden, ob der Agent explorieren (Zufall) oder ausnutzen (beste Aktion) soll. */

    /* Wenn Explorieren (Zufallsaktion) gewählt ist:
       Tipp: Wähle zufällig eine Aktion aus den gültigen Aktionen aus und gib diese zurück. */

    /* Wenn Ausnutzen (beste Aktion) gewählt ist:
       Tipp: Hole die Q-Werte für alle gültigen Aktionen und wähle die Aktion mit dem höchsten Q-Wert. */
   int valid_moves[COLS];
   int num_moves = 0;

   // 获取合法动作
   get_valid_moves(board, valid_moves, &num_moves);

   // 防御：没有合法动作
   if (num_moves == 0) return -1;

   // ε-greedy
   if (train && ((double)rand() / RAND_MAX) < EPSILON) {
      // exploration
      int idx = rand() % num_moves;
      return valid_moves[idx];
   } else {
      // exploitation（选最大Q）
      float best_q = -FLT_MAX;
      int best_action = valid_moves[0];

      for (int i = 0; i < num_moves; i++) {
         int action = valid_moves[i];
         float q = get_q_value(table, state, action);

         if (q > best_q) {
            best_q = q;
            best_action = action;
         }
      }

      return best_action;
   }

}

/* 
Funktion zur Aktualisierung des Q-Werts für ein bestimmtes Zustand-Aktion-Paar in der Q-Tabelle
Parameter:
- table: Die Q-Tabelle, die die Werte der Zustand-Aktion-Paare speichert
- state: Der aktuelle Zustand des Spiels (gehashtes Board-Layout)
- action: Die im aktuellen Zustand gewählte Aktion
- reward: Die Belohnung, die nach der Ausführung der Aktion erhalten wurde
- next_state: Der Zustand, der sich aus der ausgeführten Aktion ergibt
- terminal: Flag, das anzeigt, ob der nächste Zustand ein Endzustand ist (1 falls das Spiel endete, 0 sonst) 
*/
void update_q_value(QTable *table, uint64_t state, int action, int reward, uint64_t next_state, int terminal) {
    // 当前Q值
    float current_q = get_q_value(table, state, action);

    float target;

    if (terminal) {
        //终局：没有未来奖励
        target = reward;
    } else {
        // 把 next_state 转成 board
        char next_board[ROWS][COLS];
        hash_to_state(next_state, next_board);

        int valid_moves[COLS];
        int num_moves = 0;

        get_valid_moves(next_board, valid_moves, &num_moves);

        // 找 max Q(s', a')
        float max_q = -FLT_MAX;

        for (int i = 0; i < num_moves; i++) {
            int a = valid_moves[i];
            float q = get_q_value(table, next_state, a);

            if (q > max_q) {
                max_q = q;
            }
        }

        // 如果没有合法动作（理论上不会，但防御）
        if (num_moves == 0) {
            max_q = 0.0f;
        }

        target = reward + GAMMA * max_q;
    }

    // Q 更新
    float new_q = current_q + ALPHA * (target - current_q);

    set_q_value(table, state, action, new_q);
}
