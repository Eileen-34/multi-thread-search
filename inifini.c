// Diese Datei ist nur für Init- und Finish-Funktionen erstellt.

#include "os.h"

void init(void)
{
    gFirst = NULL;
    pthread_mutex_init(&gListMutex, NULL);
    CreateLogDir();
    GenList();
}

void finish(void)
{
    ShowList();
    FreeMemory();
    printf("\nDas Programm wurde erfolgreich abgeschlossen.\n");
}
