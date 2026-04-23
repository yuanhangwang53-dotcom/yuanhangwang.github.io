Das Ziel dieser Semesteraufgabe ist es ein Vier-Gewinnt-Spiel zu implementieren, in dem zwei Reinforcement-Learning-Agenten mithilfe von Q-Learning gegeneinander spielen und dabei lernen.

Reinforcement Learning ist ein Ansatz des maschinellen Lernens zur Lösung von sequentiellen Entscheidungsfindungsproblemen, bei denen ein Agent durch eine Serie von Aktionen lernt, wie er in einer Umgebung agieren soll, um eine langfristige Belohnung zu maximieren.

Für weitere Informationen zu Reinforcement Learning sowie zur Implementierung und Umsetzung siehe das Vorlesungsskript.

## Übersicht über Funktionen und Dateien
Alle Funktionen sind ausführlich dokumentiert, um das Verständnis zu verbessern, und enthalten hilfreiche Tipps zur Implementierung. Schau dir daher die Kommentare in den Dateien genau an.

### agent.c
Diese Datei enthält Funktionen für die Aktionswahl und das Q-Wert-Update eines Q-Learning-Agenten im Connect-4-Spiel, wobei eine ε-greedy Strategie zur Entscheidungsfindung sowie die Aktualisierung der Q-Werte auf Basis von Belohnungen und zukünftigen Werten implementiert ist.

Funktion zur Auswahl einer Aktion für den Agenten, basierend auf dem aktuellen Zustand und der Q-Tabelle (zu implementieren)
```C
int choose_action(uint64_t state, QTable *table, int train, char board[ROWS][COLS]) 
```

Funktion zur Aktualisierung des Q-Werts für ein bestimmtes Zustand-Aktion-Paar in der Q-Tabelle (zu implementieren)
```C
void update_q_value(QTable *table, uint64_t state, int action, int reward, uint64_t next_state, int terminal)
```

### connect_four.c
Diese Datei implementiert die grundlegenden Spielfunktionen für das Spiel Connect-4, einschließlich Spielfeldinitialisierung, Spielstein-Platzierung, Gewinnüberprüfung, Ermittlung gültiger Züge, sowie einer effizienten Methode zur Speicherung und Wiederherstellung des Spielfeldzustands in einem 64-Bit-Hashwert.

Funktion zum Initialisieren des Spielfelds durch Setzen aller Positionen auf EMPTY (zu implementieren)
```C
void initialize_board(char board[ROWS][COLS])
```

Funktion zum Drucken des aktuellen Zustands des Spielfelds (zu implementieren)
```C
void print_board(char board[ROWS][COLS])
```

Funktion zum Einwerfen eines Spielsteins in eine Spalte (zu implementieren)
```C
int drop_coin(char board[ROWS][COLS], int col, char coin)
```

Funktion zum Überprüfen, ob der aktuelle Spieler das Spiel gewonnen hat (zu implementieren)
```C
int check_win(char board[ROWS][COLS], char coin)
```

Funktion zum Überprüfen, ob vier aufeinanderfolgende Spielsteine in einer bestimmten Richtung vorhanden sind (zu implementieren)
```C
int check_direction(char board[ROWS][COLS], char coin, int row, int col, int dir_row, int dir_col)
```

Funktion zur Bestimmung gültiger Züge (Spalten, in die ein Stein fallen kann) (zu implementieren)
```C
void get_valid_moves(char board[ROWS][COLS], int valid_moves[COLS])
```

 Funktion zur Kodierung des aktuellen Spielfeldzustands in eine 64-Bit-Ganzzahl (Hash) (bereits implementiert)
```C
uint64_t state_to_hash(char board[ROWS][COLS])
```

 Funktion zur Decodierung eines Hashes (64-Bit-Ganzzahl) zurück in den Spielfeldzustand (bereits implementiert)
```C
void hash_to_state(uint64_t hash, char board[ROWS][COLS])
```

### constant.h
Diese Datei definiert Konfigurationskonstanten für das Training eines Q-Learning-Agents im Connect-4-Spiel, einschließlich Lernparametern, Spielparameter und Tabellenkonfigurationen.
  
### play_connect_four.c 
Diese Datei ermöglicht ein Connect-4-Spiel zwischen einem menschlichen Spieler und einem Q-Learning-Agenten, wobei das Spielfeld aktualisiert und am Ende das Ergebnis angezeigt wird.

Funktion zur Durchführung des Spielerzugs (zu implementieren)
```C
void player_move(char board[ROWS][COLS], char player)
```

Funktion zur Durchführung des Agentenzugs (zu implementieren)
```C
void agent_move(char board[ROWS][COLS], QTable *Q, char player)
```

### q_table.c
Diese Datei implementiert eine Q-Tabelle für einen Q-Learning-Algorithmus mit Funktionen zur Verwaltung und Speicherung von Zustands-Aktions-Werten, um das Training eines Connect-4-Agenten zu ermöglichen.

Funktion zum Erstellen und Initialisieren einer neuen Q-Tabelle mit der angegebenen Größe (bereits implementiert)
```C
QTable* create_q_table(int size)
```

Funktion zum Freigeben des für die Q-Tabelle und ihre Einträge allokierten Speichers (bereits implementiert)
```C
void free_q_table(QTable *table)
```

Funktion zum Setzen (oder Aktualisieren) des Q-Wertes für einen gegebenen Zustand und eine Aktion (bereits implementiert)
```C
void set_q_value(QTable *table, uint64_t state, int action, double value)
```

Funktion zum Abrufen des Q-Wertes für einen gegebenen Zustand und eine Aktion (bereits implementiert)
```C
double get_q_value(QTable *table, uint64_t state, int action)
```

Funktion zum Speichern der Q-Tabelle in einer Datei (bereits implementiert)
```C
void save_q_table(QTable *table, const char *filename, int num_actions)
```

Funktion zum Laden der Q-Tabelle aus einer Datei (bereits implementiert)
```C
QTable* load_q_table(const char *filename, int num_actions)
```

### train_agents.c
Diese Datei trainiert zwei Q-Learning-Agenten im Connect-4-Spiel, indem es sie in mehreren Spielen gegeneinander antreten lässt, ihre Q-Tabellen aktualisiert und periodische Evaluationen durchführt, um ihren Lernfortschritt zu verfolgen und anschließend zu speichern.

Funktion zum Trainieren der beiden Agenten gegeneinander im Connect-4-Spiel
```C
void train_agents(QTable *Q1, QTable *Q2)  
```

### evaluations_scripts/evaluation.c
Diese Datei führt die Evaluation und Visualisierung von zwei Q-Learning-Agenten durch, die im Connect-4-Spiel gegeneinander antreten, und erstellt Diagramme zur Darstellung der Erfolgs- und Unentschiedenraten beider Agenten, einschließlich ihrer Standardabweichungen.

 Funktion initialisiert EvaluationStats und allokiere Speicher für die Felder (bereits implementiert)
```C
EvaluationStats initialize_evaluation_stats(int num_intervals);
```

Funktion führt eine Evaluierung der Agenten durch (bereits implementiert)
```C
void perform_evaluation(QTable *Q1, QTable *Q2, int episode, int counter, EvaluationStats eval_stats)
```

Funktion gibt den Speicher der EvaluationStats-Struktur frei (bereits implementiert)
```C
void free_evaluation_stats(EvaluationStats eval_stats);
```

Funktion zum Erstellen von Diagrammen und Visualisierungen der Ergebnisse (bereits implementiert)
```C
void generate_plots(EvaluationStats eval_stats, int num_intervals);
```


## Bitmaps

Bitmaps (oder Bitfelder) sind Datenstrukturen, die zur effizienten Speicherung und Verarbeitung binärer Informationen genutzt werden. Jede Informationseinheit in einem Bitmap wird durch ein einzelnes Bit repräsentiert – entweder 0 oder 1. Dies ermöglicht eine kompakte Darstellung und schnelle Verarbeitung.

### Eigenschaften von Bitmaps

1. **Speicherplatzsparend**: Bitmaps verwenden einen Bit pro Informationseinheit. Dies ist ideal für Daten, die nur zwei Zustände haben (z.B. „an“ oder „aus“, „besetzt“ oder „frei“). Bei 64-Bit-Variablen können z.B. 64 Informationen in einer einzigen Zahl gespeichert werden.
   
2. **Schnelle Zugriffe**: Bitmaps erlauben schnelle Abfragen und Änderungen. Durch einfache Bit-Operationen (wie `AND`, `OR`, `XOR`, und `SHIFT`) kann auf die Werte jedes Bits direkt zugegriffen oder diese geändert werden.

3. **Komprimierte Datenstruktur**: Im Vergleich zu Arrays oder Listen benötigt eine Bitmap weniger Speicherplatz, wenn die Daten nur binär sind. Statt ein Array von Booleans zu nutzen, kann eine 64-Bit-Ganzzahl 64 Werte speichern, während ein Array von 64 Booleans typischerweise mehr Speicher verbraucht.

### Aufbau und Funktionsweise von Bitmaps

Bitmaps bestehen aus Bits, die in einer linearen Abfolge organisiert sind. Jedes Bit hat eine Position, die von 0 an aufwärts zählt:
- **Bit-Index**: Der Index gibt die Position eines Bits im Bitmap an.
- **Bit-Wert**: Jedes Bit hat den Wert `1` oder `0`.

Man kann Bitmaps entweder als eindimensionale Folge (Bitfeld) oder als mehrdimensionale Struktur (Bitmatrix) betrachten, abhängig davon, wie sie interpretiert werden sollen.

### Beispiele für Bit-Operationen in Bitmaps

1. **Setzen eines Bits**: Um das Bit an Position `n` auf `1` zu setzen, verwendet man eine `OR`-Operation:
	```C
   bitmap |= (1 << n);
   ```

2. **Löschen eines Bits**: Um das Bit an Position `n` auf `0` zu setzen, verwendet man eine `AND`-Operation mit einer invertierten Maske:
   ```c
   bitmap &= ~(1 << n);
   ```

3. **Überprüfen eines Bits**: Um zu prüfen, ob das Bit an Position `n` gesetzt ist, verwendet man eine `AND`-Operation:
   ```c
   if (bitmap & (1 << n)) { /* Bit ist 1 */ }
   ```

4. **Umschalten eines Bits**: Um das Bit an Position `n` zu invertieren (also `0` in `1` und `1` in `0` umzuwandeln), verwendet man `XOR`:
   ```c
   bitmap ^= (1 << n);
   ```

