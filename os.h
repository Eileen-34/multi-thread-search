// Dies ist die Header-Datei für das gesamte Programm.
#ifndef OS_H
#define OS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <dirent.h>
#include <unistd.h>

#ifdef _WIN32
    #include <windows.h>
#endif

// Präprozessorvariablen
#define NUM_THREADS 6 // Anzahl der Threads
#define SEARCH_PATTERN " the " // Suchmuster
#define MAX_FILENAME_LEN 256
#define SEARCH_DIR "./ToSearch"
#define MAX_LINE_LEN 1024
#define LOG_DIR "./logs"

// Datentypen: Node-Struktur für Dateiliste
typedef struct Node
{
    char filename[MAX_FILENAME_LEN];
    pthread_mutex_t mutex;
    int thread_number;
    int found;
    struct Node* next;
} Node;

// Funktionsprototypen
void init(void);
void finish(void);
void GenList(void);
void Add2List(const char* filename);
int Search(const char* filename);
void ShowList(void);
void FreeMemory(void);
void* ThrdFunc(void* arg);
void CreateLogDir(void);

// Globale Variablen
Node* gFirst;
pthread_mutex_t gListMutex;
#endif // OS_H
