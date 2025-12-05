# Allzweck-Makefile
#
# Vorteile:
# * Es gibt Unterstützung für MacOS und Windows.
# * C- und O-Dateien werden getrennt gespeichert.
#
# Achtung: Die Datei CMakeLists.txt muss gelöscht werden, wenn das Programm unter Windows ausgeführt werden soll.
#
#-------------------------------------

# Betriebssystem erkennen
ifeq ($(OS),Windows_NT)
    DETECTED_OS := Windows
    ZIEL = search.exe
    RM = del /Q
    MKDIR = mkdir
    RMDIR = rmdir /S /Q
    SEP = \\
else
    DETECTED_OS := $(shell uname -s)
    ZIEL = search
    RM = rm -f
    MKDIR = mkdir -p
    RMDIR = rm -rf
    SEP = /
endif

# Quelldateien
SRC = os.c sched.c inifini.c progs.c

# Header-Datei
HDR = os.h

# Verzeichnis für Objektdateien
OBJ_DIR = obj

# Objektdateien
OBJ = $(SRC:%.c=$(OBJ_DIR)$(SEP)%.o)

# Compiler und Flags
CC = gcc
CFLAGS = -Wall -pthread
LDFLAGS = -pthread

# Standardziel
all: $(ZIEL)

# Objektverzeichnis erstellen
$(OBJ_DIR):
	@echo Erstelle Objektverzeichnis ...
	@$(MKDIR) $(OBJ_DIR)

# Linker
$(ZIEL): $(OBJ_DIR) $(OBJ)
	@echo Verknüpfe ...
	$(CC) $(LDFLAGS) -o $(ZIEL) $(OBJ)
	@echo Build complete: $(ZIEL)

# Compiler (Windows)
ifeq ($(DETECTED_OS),Windows)
$(OBJ_DIR)$(SEP)%.o: %.c $(HDR)
	@echo Kompiliere $<...
	$(CC) $(CFLAGS) -c $< -o $@
else
# Compiler (Mac/Linux)
$(OBJ_DIR)/%.o: %.c $(HDR)
	@echo Kompiliere $<...
	$(CC) $(CFLAGS) -c $< -o $@
endif

# Run
run: $(ZIEL)
	@echo Führe das Programm aus ...
	@./$(ZIEL)

# Clean
ifeq ($(DETECTED_OS),Windows)
clean:
	@echo Lösche die obj-Dateien und die log-Dateien ...
	@if exist $(OBJ_DIR) $(RMDIR) $(OBJ_DIR)
	@if exist $(ZIEL) $(RM) $(ZIEL)
	@if exist logs $(RMDIR) logs
	@echo Das Löschen ist erfolgreich abgeschlossen.
else
clean:
	@echo Lösche die obj-Dateien und die Log-Dateien ...
	@$(RMDIR) $(OBJ_DIR)
	@$(RM) $(ZIEL)
	@$(RMDIR) logs
	@echo Das Löschen ist erfolgreich abgeschlossen.
endif

.PHONY: all run clean

#  =============  EOF  =============