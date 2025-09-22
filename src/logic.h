#ifndef LOGIC_H
#define LOGIC_H

#include <windows.h>

// Estructura de datos para una nota
typedef struct {
    char titulo[100];
    char descripcion[256];
} Nota;

// Funciones de lógica de negocio
int crear_nota(const char* titulo, const char* descripcion);
int leer_notas(Nota* notas, int max_notas);
int eliminar_nota(const char* titulo);

// Constantes
#define MAX_TITULO 100
#define MAX_DESCRIPCION 256
#define MAX_NOTAS 100
#define ARCHIVO_NOTAS "notas.txt"

#endif // LOGIC_H 