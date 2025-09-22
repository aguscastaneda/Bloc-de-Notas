#ifndef FILE_OPS_H
#define FILE_OPS_H

#include <windows.h>
#include "logic.h"

// Funciones de manejo de archivos
char* obtener_ruta_notas(void);
int guardar_nota_en_archivo(const Nota* nota);
int leer_notas_desde_archivo(Nota* notas, int max_notas);
int eliminar_nota_del_archivo(const char* titulo);
int crear_archivo_si_no_existe(void);
int limpiar_archivo(void);
int verificar_permisos_archivo(void);

// Constantes para el formato del archivo
#define SEPARADOR_NOTA "---NOTA---"
#define PREFIJO_TITULO "Titulo: "
#define PREFIJO_DESCRIPCION "Descripcion: "

#endif // FILE_OPS_H 