#ifndef QTABLE_H
#define QTABLE_H
#include "constant.h"

/*
 Struktur zur Darstellung von Zustand-Aktions-Paaren und den entsprechenden Q-Werten
 @state: Der Zustand des Spiels als 64-Bit-Ganzzahl (Hash)
 @q_values: Array zur Speicherung der Q-Werte für jede mögliche Aktion
 @next: Zeiger auf den nächsten Eintrag, falls eine Kollision in der Q-Tabelle auftritt (Verkettete Liste)
*/
typedef struct StateActions {
    uint64_t state;
    double q_values[NUM_ACTIONS];
    struct StateActions *next;
} StateActions;

/*
Struktur zur Darstellung der Q-Tabelle
Array von Zeigern auf StateActions, um die Einträge der Tabelle zu speichern
Die Anzahl der Slots in der Q-Tabelle
*/
typedef struct QTable {
    StateActions **entries;
    uint64_t size;
} QTable;

uint64_t hash(uint64_t state, uint64_t size);
QTable* create_q_table(int size);
StateActions* create_state_actions(uint64_t state, int action, double value);
void free_q_table(QTable *table);
void set_q_value(QTable *table, uint64_t state, int action, double value);
double get_q_value(QTable *table, uint64_t state, int action);
void save_q_table(QTable *table, const char *filename, int num_actions);
QTable* load_q_table(const char *filename, int num_actions);

#endif 
