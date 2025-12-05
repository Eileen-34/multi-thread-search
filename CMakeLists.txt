cmake_minimum_required(VERSION 3.10)
project(MultithreadedSearch C)

set(CMAKE_C_STANDARD 99)

# Finde Threads package
find_package(Threads REQUIRED)

# Quelldateien
set(SOURCES
        os.c
        sched.c
        inifini.c
        progs.c
)

# Header-Datei
set(HEADERS
        os.h
)

# Ausführbare Datei erstellen
add_executable(search ${SOURCES} ${HEADERS})

# pthread-Bibliothek verknüpfen
target_link_libraries(search Threads::Threads)

# Warnungen von Compiler hinzufügen
target_compile_options(search PRIVATE -Wall -Wextra)

# Ausgabeverzeichnis festlegen
set_target_properties(search PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)