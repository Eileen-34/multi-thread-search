// Diese Datei enthält nur die main-Funktion.

#include "os.h"

int main(void)
{
    pthread_t threads[NUM_THREADS]; // Array für Thread-Handles
    int thread_nums[NUM_THREADS]; // Thread-Nummern (1 bis NUM_THREADS, also 6)
    int i;

    init(); // Globale Datenstrukturen initialisieren (z.B. Node-Liste)

    for (i = 0; i < NUM_THREADS; i++)
    {
        thread_nums[i] = i + 1;
        pthread_create(&threads[i], NULL, ThrdFunc, &thread_nums[i]); // Thread erstellen und ThrdFunc mit Nummer starten
    }

    for (i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL); // Blockiert bis Thread i beendet ist
    }

    finish(); // Aufräumen (z.B. Mutex freigeben, Speicher löschen)

    return 0;
}
