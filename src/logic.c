#include "logic.h"
#include "file_ops.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Función para crear una nueva nota
int crear_nota(const char* titulo, const char* descripcion) {
    if (!titulo || !descripcion || strlen(titulo) == 0) {
        return 0; // Error: datos inválidos
    }
    
    Nota nueva_nota;
    strncpy(nueva_nota.titulo, titulo, MAX_TITULO - 1);
    nueva_nota.titulo[MAX_TITULO - 1] = '\0';
    
    strncpy(nueva_nota.descripcion, descripcion, MAX_DESCRIPCION - 1);
    nueva_nota.descripcion[MAX_DESCRIPCION - 1] = '\0';
    
    return guardar_nota_en_archivo(&nueva_nota);
}

// Función para leer todas las notas
int leer_notas(Nota* notas, int max_notas) {
    if (!notas || max_notas <= 0) {
        return 0;
    }
    
    return leer_notas_desde_archivo(notas, max_notas);
}

// Función para eliminar una nota por título
int eliminar_nota(const char* titulo) {
    if (!titulo || strlen(titulo) == 0) {
        return 0; // Error: título inválido
    }
    
    return eliminar_nota_del_archivo(titulo);
}



 