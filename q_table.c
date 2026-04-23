#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "q_table.h"

/*
Hash-Funktion, um einen gegebenen Zustand auf einen Slot in der Q-Tabelle abzubilden
Parameter:
- state: 64-Bit-Ganzzahl, die den codierten Zustand des Spiels repräsentiert
- size: die Größe der Q-Tabelle (Anzahl der Slots)
Rückgabewert: Hash-Wert als Slot-Index
*/
uint64_t hash(uint64_t state, uint64_t size) {
    return state % size;
}

/*
Funktion zum Erstellen und Initialisieren einer neuen Q-Tabelle mit der angegebenen Größe
Allokiert Speicher für die Q-Tabelle und ihre Einträge
Parameter:
- size: die Anzahl der Slots in der Q-Tabelle
Rückgabewert: Zeiger auf die initialisierte Q-Tabelle oder NULL, falls die Allokation fehlschlägt
*/
QTable* create_q_table(int size) {
    QTable *table;
    int i;
    if (size <= 0) {
        fprintf(stderr, "Ungültige Tabellengröße.\n");
        return NULL;
    }

    /* Speicher für die Q-Tabelle-Struktur allokieren */
    table = malloc(sizeof(QTable));
    if (table == NULL) {
        fprintf(stderr, "Speicherallokation für QTable fehlgeschlagen.\n");
        return NULL;
    }

    /* Speicher für das Array der Einträge (Array von Zeigern auf StateActions) allokieren */
    table->entries = malloc(size * sizeof(StateActions*));
    if (table->entries == NULL) {
        fprintf(stderr, "Speicherallokation für QTable-Einträge fehlgeschlagen.\n");
        free(table);
        return NULL;
    }

    /* Initialisiere jeden Eintrag in der Tabelle auf NULL (leerer Slot) */
    for (i = 0; i < size; i++) {
        table->entries[i] = NULL;
    }
    table->size = size;
    return table;
}

/*
Funktion zum Erstellen eines neuen StateActions-Eintrags für einen gegebenen Zustand und eine Aktion
Initialisiert den Q-Wert für die angegebene Aktion
Parameter:
- state: 64-Bit-Ganzzahl, die den Zustand repräsentiert
- action: Index der Aktion, die mit dem gegebenen Q-Wert initialisiert werden soll
- value: Anfangs-Q-Wert für die angegebene Aktion
Rückgabewert: Zeiger auf den erstellten StateActions-Eintrag oder NULL, falls die Allokation fehlschlägt
*/
StateActions* create_state_actions(uint64_t state, int action, double value) {
    int i;
    StateActions *entry = malloc(sizeof(StateActions));
    if (entry == NULL) {
        fprintf(stderr, "Speicherallokation für StateActions fehlgeschlagen.\n");
        return NULL;
    }
    entry->state = state;

    /* Initialisiere alle Q-Werte zufällig; setze die angegebene Aktion auf den gegebenen Wert */
    for (i = 0; i < NUM_ACTIONS; i++) {
        if (i == action) {
            entry->q_values[i] = value;
        } else {
            entry->q_values[i] = (double)rand() / RAND_MAX;
        }
    }
    /* Initialisiere den Next-Pointer auf NULL für verkettete Listen */
    entry->next = NULL;
    return entry;
}

/*
Funktion zum Freigeben des für die Q-Tabelle und ihre Einträge allokierten Speichers
Parameter:
- table: Zeiger auf die zu freigebende Q-Tabelle
*/
void free_q_table(QTable *table) {
    uint64_t i;
    for (i = 0; i < table->size; i++) {
        StateActions *entry = table->entries[i];
        /* Befreie jede verkettete Liste in jedem Slot */
        while (entry != NULL) {
            StateActions *prev = entry;
            entry = entry->next;
            free(prev);
        }
    }
    /* Befreie das Einträge-Array
    Befreie die Q-Tabelle-Struktur selbst */
    free(table->entries); 
    free(table);           
}

/*
Funktion zum Setzen (oder Aktualisieren) des Q-Wertes für einen gegebenen Zustand und eine Aktion
Falls der Zustand nicht existiert, wird er erstellt
Parameter:
- table: Zeiger auf die Q-Tabelle
- state: 64-Bit-Ganzzahl, die den Zustand repräsentiert
- action: Index der Aktion, für die der Q-Wert gesetzt werden soll
- value: zu setzender Q-Wert
*/
void set_q_value(QTable *table, uint64_t state, int action, double value) {
    StateActions *prev, *entry;
    uint64_t slot = hash(state, table->size); /* Bestimme Slot in der Tabelle */
    entry = table->entries[slot];

    if (entry == NULL) {
        /* Erstelle einen neuen Eintrag, falls der Slot leer ist */
        table->entries[slot] = create_state_actions(state, action, value);
        return;
    }

    /* Suche nach dem Zustand in der verketteten Liste für diesen Slot */
    while (entry != NULL) {
        if (entry->state == state) {
            /* Aktualisiere Q-Wert, falls der Zustand existiert */
            entry->q_values[action] = value;
            return;
        }
        prev = entry;
        entry = entry->next;
    }

    /* Falls der Zustand nicht gefunden wurde, erstelle einen neuen Eintrag und verknüpfe ihn */
    prev->next = create_state_actions(state, action, value);
}

/*
Funktion zum Abrufen des Q-Wertes für einen gegebenen Zustand und eine Aktion
Falls das Zustand-Aktion-Paar nicht existiert, wird es mit einem zufälligen Q-Wert erstellt
Parameter:
- table: Zeiger auf die Q-Tabelle
- state: 64-Bit-Ganzzahl, die den Zustand repräsentiert
- action: Index der Aktion, für die der Q-Wert abgerufen werden soll
Rückgabewert: Q-Wert für das angegebene Zustand-Aktion-Paar
*/
double get_q_value(QTable *table, uint64_t state, int action) {
    double value;
    StateActions *entry;
    uint64_t slot = hash(state, table->size); /* Bestimme Slot in der Tabelle */
    entry = table->entries[slot];

    /* Suche nach dem Zustand in der verketteten Liste für diesen Slot */
    while (entry != NULL) {
        if (entry->state == state) {
            /* Rückgabe des Q-Wertes, falls gefunden */
            return entry->q_values[action]; 
        }
        entry = entry->next;
    }

    /* Falls das Zustand-Aktion-Paar nicht gefunden wurde, erstelle es mit einem zufälligen Q-Wert */
    value = (double)rand() / RAND_MAX;
    set_q_value(table, state, action, value);
    return value;
}

/*
Funktion zum Speichern der Q-Tabelle in einer Datei
Parameter:
- table: Zeiger auf die Q-Tabelle
- filename: Name der Datei zum Speichern
- num_actions: Anzahl der möglichen Aktionen (für Array-Größe in StateActions)
*/
void save_q_table(QTable *table, const char *filename, int num_actions) {
    uint64_t i;
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Fehler beim Öffnen der Datei zum Schreiben");
        return;
    }

    /* Schreibe die Größe der Tabelle */
    fwrite(&table->size, sizeof(uint64_t), 1, file);

    /* Iteriere über jeden Slot in der Tabelle */
    for (i = 0; i < table->size; i++) {
        StateActions *entry = table->entries[i];
        while (entry != NULL) {
            fwrite(&entry->state, sizeof(uint64_t), 1, file); /* Schreibe Zustand */
            fwrite(entry->q_values, sizeof(double), num_actions, file); /* Schreibe Q-Werte */
            entry = entry->next;
        }
    }
    fclose(file);
}

/*
Funktion zum Laden der Q-Tabelle aus einer Datei
Parameter:
- filename: Name der Datei zum Laden
- num_actions: Anzahl der möglichen Aktionen (für Array-Größe in StateActions)
Rückgabewert: Zeiger auf die geladene Q-Tabelle oder NULL, falls das Laden fehlschlägt
*/
QTable* load_q_table(const char *filename, int num_actions) {
    QTable *table;
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Fehler beim Öffnen der Datei zum Lesen");
        return NULL;
    }

    table = (QTable *)malloc(sizeof(QTable));
    if (!table) {
        perror("Speicherallokation für QTable fehlgeschlagen");
        fclose(file);
        return NULL;
    }

    /* Lese die Größe der Tabelle */
    fread(&table->size, sizeof(uint64_t), 1, file);

    /* Speicher für das Einträge-Array allokieren */
    table->entries = (StateActions **)calloc(table->size, sizeof(StateActions *));
    if (!table->entries) {
        perror("Speicherallokation für QTable-Einträge fehlgeschlagen");
        free(table);
        fclose(file);
        return NULL;
    }

    /* Lese jeden Eintrag aus der Datei */
    while (!feof(file)) {
        uint64_t state;
        StateActions *new_entry;
        double *q_values = malloc(num_actions * sizeof(double));
        if (q_values == NULL) break;

        if (fread(&state, sizeof(uint64_t), 1, file) != 1) break;
        if ((int) fread(q_values, sizeof(double), num_actions, file) != num_actions) break;

        /* Erstelle einen neuen Eintrag für den Zustand */
        new_entry = (StateActions *)malloc(sizeof(StateActions));
        if (!new_entry) {
            perror("Speicherallokation für StateActions fehlgeschlagen");
            /* Freigegebenen Speicher freigeben und zurückkehren */
            free_q_table(table);
            fclose(file);
            return NULL;
        }

        new_entry->state = state;
        memcpy(new_entry->q_values, q_values, num_actions * sizeof(double));
        new_entry->next = table->entries[state % table->size];
        table->entries[state % table->size] = new_entry;
    }

    fclose(file);
    return table;
}
