// Diese Datei enthält die folgenden Funktionen: GenList, Add2List, Search, ShowList und FreeMemory.

#include "os.h"
#include <sys/stat.h>
#include <errno.h>

void CreateLogDir(void)
{
#ifdef _WIN32
    // Windows
    int result = _mkdir(LOG_DIR);
#else
    // Mac/Linux
    int result = mkdir(LOG_DIR, 0755);
#endif

    if (result == 0)
    {
        printf("Log-Verzeichnis '%s' erstellt\n", LOG_DIR);
    }
    else if (errno == EEXIST)
    {
        // Directory already exists - that's okay
        printf("Log-Verzeichnis '%s' existiert bereits\n", LOG_DIR);
    }
    else
    {
        fprintf(stderr, "WARNUNG: Log-Verzeichnis konnte nicht erstellt werden\n");
        perror("mkdir");
    }
}

void GenList(void) {
    DIR* dir;
    struct dirent* entry;
    int dir_error = 0;

    dir = opendir(SEARCH_DIR);

    if (dir == NULL)
    {
        fprintf(stderr, "Fehler: Verzeichnis konnte nicht geöffnet werden %s\n", SEARCH_DIR);
        fprintf(stderr, "Bitte erstellen Sie das Verzeichnis und fügen Sie einige Textdateien hinzu.\n");
        dir_error = 1;
    }

    if (!dir_error)
    {
        while ((entry = readdir(dir)) != NULL)
        {
            // . und .. überspringen
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            {
                continue;
            }

            // Verzeichnisse überspringen, also nur Dateien verarbeiten
            if (entry->d_type == DT_DIR)
            {
                continue;
            }

            Add2List(entry->d_name);
        }

        closedir(dir);
    }
}

void Add2List(const char* filename) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    int malloc_error = 0;

    if (newNode == NULL)
    {
        fprintf(stderr, "Fehler: Memory allocation fehlgeschlagen für '%s'\n", filename);
        malloc_error = 1;
    }

    if (!malloc_error) {
        strncpy(newNode->filename, filename, MAX_FILENAME_LEN - 1);
        newNode->filename[MAX_FILENAME_LEN - 1] = '\0';
        pthread_mutex_init(&newNode->mutex, NULL);
        newNode->thread_number = 0;
        newNode->found = 0;
        newNode->next = NULL;

        pthread_mutex_lock(&gListMutex);

        if (gFirst == NULL)
        {
            gFirst = newNode;
        }
        else
        {
            newNode->next = gFirst;
            gFirst = newNode;
        }

        pthread_mutex_unlock(&gListMutex);
    }
}

int Search(const char* filename)
{
    char filepath[MAX_FILENAME_LEN + 50];
    FILE* file;
    char line[MAX_LINE_LEN];
    int found = 0;
    int file_error = 0;

    sprintf(filepath, "%s/%s", SEARCH_DIR, filename);

    file = fopen(filepath, "r");

    if (file == NULL)
    {
        fprintf(stderr, "Fehler: Datei konnte nicht geöffnet werden %s\n", filepath);
        file_error = 1;
    }

    if (!file_error)
    {
        while (fgets(line, MAX_LINE_LEN, file) != NULL && !found)
        {
            if (strstr(line, SEARCH_PATTERN) != NULL)
            {
                found = 1;
            }
        }

        fclose(file);
    }
    return found;
}


void ShowList(void)
{
    Node* current = gFirst;
    int count = 0;

    printf("===============================================\n");
    printf("Suchergebnisse für Muster: \"%s\"\n", SEARCH_PATTERN);
    printf("===============================================\n");

    while (current != NULL)
    {
        count++;
        printf("Datei: %-10s | Thread: %d | Gefunden: %-4s |\n",
               current->filename,
               current->thread_number,
               current->found ? "JA" : "NEIN");
        current = current->next;
    }

    printf("===============================================\n");
    printf("Insgesamt verarbeitete Dateien: %d\n", count);
    printf("===============================================\n");
}

void FreeMemory(void)
{
    Node* current = gFirst;
    Node* temp;

    while (current != NULL)
    {
        temp = current;
        current = current->next;
        pthread_mutex_destroy(&temp->mutex);
        free(temp);
    }

    pthread_mutex_destroy(&gListMutex);
}
