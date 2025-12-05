// Diese Datei ist ausschließlich für ThrdFunc erstellt, das die Thread-Scheduling-Logik kapselt
// und die Thread-Ausführung steuert.

#include "os.h"

void* ThrdFunc(void* arg)
{
    int my_thread_num = *((int*)arg); // Thread-Nummer aus Argument extrahieren

    // oder Casting
    // int* thread_num_ptr = (int*)arg;
    // int my_thread_num = *thread_num_ptr;

    char logfile[50]; // Puffer für Logdatei-Namen
    FILE* log; // Datei-Handle für Thread-Log
    Node* current; // Zeiger auf aktuelle Node in Liste
    int result; // Suchergebnis (0/1)
    int log_error = 0;

    // Logdatei-Namen generieren: thread_X.log
    sprintf(logfile, "%s/thread_%d.log", LOG_DIR, my_thread_num);
    log = fopen(logfile, "w");

    if (log == NULL)
    {
        fprintf(stderr, "Fehler: Logdatei '%p' für Thread %p  konnte nicht erstellt werden \n", &my_thread_num, &logfile);
        log_error = 1;
    }

    if (!log_error)
    {
        fprintf(log, "Thread %d gestartet\n", my_thread_num);
        fflush(log); // Sofort in Datei schreiben
    }
    current = gFirst; // Mit erster Node beginnen

    // Alle Nodes in der Liste durchlaufen
    while (current != NULL)
    {
        if (current->thread_number == 0) // Node ist noch frei verfügbar
        {
            // Versuch, Mutex zu sperren (nicht-blockierend)
            if (pthread_mutex_trylock(&current->mutex) == 0)
            {
                // Erfolgreich gesperrt und Node übernehmen
                current->thread_number = my_thread_num;
                pthread_mutex_unlock(&current->mutex);

                if (!log_error)
                {
                    // Verarbeitung protokollieren
                    fprintf(log, "Thread %d: Datei wird verarbeitet '%s'\n", my_thread_num, current->filename);
                    fflush(log);
                }

                // Datei durchsuchen
                result = Search(current->filename);
                current->found = result;

                if (!log_error)
                {
                    // Ergebnis protokollieren
                    fprintf(log, "Thread %d: Datei fertiggestellt '%s' - Muster %s\n",
                            my_thread_num, current->filename, result ? "GEFUNDEN" : "NICHT GEFUNDEN");
                    fflush(log);
                }
            }
            else
            {
                if (!log_error)
                {
                    // Mutex bereits gesperrt
                    fprintf(log, "Thread %d: Datei '%s' ist bereits gesperrt\n", my_thread_num, current->filename);
                    fflush(log);
                }
            }
        }
        else
        {
            if (!log_error)
            {
                // Node bereits von anderem Thread belegt
                fprintf(log, "Thread %d: Datei '%s' wird von Thread %d verarbeitet\n",
                        my_thread_num, current->filename, current->thread_number);
                fflush(log);
            }
        }

        current = current->next; // Nächste Node
    }


    // Abschluss-Logging (nur wenn Log verfügbar)
    if (!log_error)
    {
        fprintf(log, "Thread %d beendet\n", my_thread_num);
        fclose(log); // Logdatei schließen
    }

    if (log_error)
    {
        fprintf(stderr, "Warnung: Thread %d hat ohne Logdateigearbeitet \n", my_thread_num);
    }
    return NULL; // Thread-Funktion beenden
}
