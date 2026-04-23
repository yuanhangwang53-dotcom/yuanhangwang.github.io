#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <math.h>
#include "connect_four.h"
#include "agent.h"
#include "q_table.h"

/* schließen Sie diese Zeile aus, um zu prüfen, ob Ihr Code mit ANSI C konform ist */
#define EVAL_ENABLED 1


#ifdef EVAL_ENABLED
#include "evaluation_scripts/evaluation.h"
#endif

/* 
Funktion zum Trainieren der beiden Agenten im Connect-4-Spiel
Parameter:
- Q1: Zeiger auf die Q-Tabelle von Agent 1
- Q2: Zeiger auf die Q-Tabelle von Agent 2
*/
void train_agents(QTable *Q1, QTable *Q2) {
    /* Initialisiere Variablen für das Spielfeld und Spielparameter */
    /* ... */

    /* Berechne die Anzahl der Evaluierungsintervalle während des Trainings */
    #ifdef EVAL_ENABLED
    int num_intervals = EPISODES / EVAL_STEPS;
    int counter = 0;

    /* Speicherplatz für Evaluierungsergebnisse allokieren */
    EvaluationStats eval_stats = initialize_evaluation_stats(num_intervals);
    #endif

    /* Haupt-Trainingsschleife */
    for (int episode = 0; episode < EPISODES; episode++) {
        /* Führe eine Evaluierung durch, wenn das aktuelle Intervall erreicht ist */
        #ifdef EVAL_ENABLED
        if (episode % EVAL_STEPS == 0) {
            perform_evaluation(Q1, Q2, episode, counter, eval_stats);
            counter++;
        }
        #endif
        /* Initialisiere das Spielfeld und setze Variablen für eine neue Episode zurück */
        /* ... */

        bool terminal = false;
        /*  Spiele eine Runde, bis ein terminaler Zustand (Gewinn/Unentschieden) erreicht ist */
        while (!terminal) {
            /* Die Hauptlogik des Spiels wird hier implementiert, sowie der Lernprozess beider Agenten (siehe Skript) */
            /* ... */
        }
    }
    
    /* Nach Abschluss des Trainings: 
       Generiere Diagramme zur Visualisierung der Trainingsergebnisse */ 
    #ifdef EVAL_ENABLED
    generate_plots(eval_stats, num_intervals);

    /* Gebe den allokierten Speicher für Evaluierungsergebnisse frei */
    free_evaluation_stats(&eval_stats);
    #endif
}

int main() {
    /*
    Um zu prüfen, ob Ihre Implementierung mit unseren typischen Compiler-Flags übereinstimmt, schließen Sie #define EVAL_ENABLED 1 in Zeile 11 aus und verwenden Sie 
    gcc -ansi -pedantic -Wall -Wextra train_agents.c connect_four.c agent.c q_table.c -o no_eval_train_agents 

    Um die vollständige Auswertung durchzuführen, um zu sehen, ob Ihre Implementierung funktioniert, fügen Sie #define EVAL_ENABLED 1 in Zeile 11 ein und verwenden Sie
    gcc train_agents.c connect_four.c agent.c q_table.c evaluation_scripts/evaluation.c evaluation_scripts/supportLib.c evaluation_scripts/pbPlots.c -o train_agents_with_eval
    */
    srand(time(NULL));  /* Initialisiere den Zufallsgenerator */

    int size = (int)(TABLE_FACTOR * INITIAL_TABLE_SIZE);
    printf("Erstelle Q-Tabelle für Agent 1...\n");
    QTable *Q1 = create_q_table(size);
    printf("Erstelle Q-Tabelle für Agent 2...\n");
    QTable *Q2 = create_q_table(size);

    printf("Starte das Training der Agenten...\n");
    train_agents(Q1, Q2);
    
    /* Speichere die Q-Tabellen der beiden Agenten */
    printf("Speichere Q-Tabelle für Agent 1...\n");
    save_q_table(Q1, "models/q_table1.dat", NUM_ACTIONS);
    printf("Speichere Q-Tabelle für Agent 2...\n");
    save_q_table(Q2, "models/q_table2.dat", NUM_ACTIONS);

    /* Gebe den Speicher der Q-Tabellen frei */
    printf("Gebe Q-Tabelle für Agent 1 frei...\n");
    free_q_table(Q1);
    printf("Gebe Q-Tabelle für Agent 2 frei...\n");
    free_q_table(Q2);

    return 0;
}
