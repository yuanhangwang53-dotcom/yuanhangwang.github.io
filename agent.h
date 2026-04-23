#ifndef AGENT_H
#define AGENT_H

#include <stdint.h>
#include "q_table.h"
#include "constant.h"

int choose_action(uint64_t state, QTable *table, int train, char board[ROWS][COLS]);
void update_q_value(QTable *table, uint64_t state, int action, int reward, uint64_t next_state, int terminal);

#endif 
