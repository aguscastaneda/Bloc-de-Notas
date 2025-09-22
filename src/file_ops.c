#include "file_ops.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>



// Función para crear el archivo si no existe
int crear_archivo_si_no_existe(void) {
    char* ruta = obtener_ruta_notas();
    
    // Intentar abrir el archivo para ver si existe
    FILE* archivo = fopen(ruta, "r");
    if (archivo) {
        fclose(archivo);
        return 1; // El archivo ya existe
    }
    
    // Si no existe, crearlo
    archivo = fopen(ruta, "w");
    if (archivo) {
        fclose(archivo);
        return 1; // Archivo creado exitosamente
    }
    
    return 0; // Error al crear el archivo
}

// Función para guardar una nota en el archivo
int guardar_nota_en_archivo(const Nota* nota) {
    if (!nota) {
        return 0;
    }
    
    char* ruta = obtener_ruta_notas();
    
    // Mostrar la ruta para depuración (temporal)
    char mensaje[512];
    snprintf(mensaje, sizeof(mensaje), "Intentando guardar en: %s", ruta);
    MessageBoxA(NULL, mensaje, "Depuración", MB_OK);
    
    // Intentar abrir el archivo en modo append
    FILE* archivo = fopen(ruta, "a");
    if (!archivo) {
        // Si no se puede abrir en append, intentar crear nuevo
        archivo = fopen(ruta, "w");
        if (!archivo) {
            // Si no se puede crear en la ruta del ejecutable, intentar en el directorio actual
            archivo = fopen(ARCHIVO_NOTAS, "a");
            if (!archivo) {
                archivo = fopen(ARCHIVO_NOTAS, "w");
                if (!archivo) {
                    MessageBoxA(NULL, "No se puede crear el archivo en ninguna ubicación", "Error", MB_OK);
                    return 0; // Error al abrir/crear el archivo
                }
            }
        }
    }
    
    // Escribir la nota al final del archivo
    fprintf(archivo, "%s\n", SEPARADOR_NOTA);
    fprintf(archivo, "%s%s\n", PREFIJO_TITULO, nota->titulo);
    fprintf(archivo, "%s%s\n", PREFIJO_DESCRIPCION, nota->descripcion);
    fprintf(archivo, "\n");
    
    // Forzar la escritura al disco
    fflush(archivo);
    fclose(archivo);
    
    return 1; // Nota guardada exitosamente
}

// Función para leer notas desde el archivo
int leer_notas_desde_archivo(Nota* notas, int max_notas) {
    if (!notas || max_notas <= 0) {
        return 0;
    }
    
    char* ruta = obtener_ruta_notas();
    
    FILE* archivo = fopen(ruta, "r");
    if (!archivo) {
        return 0; // El archivo no existe o no se puede abrir
    }
    
    int num_notas = 0;
    char linea[512];
    int leyendo_nota = 0;
    char titulo_temp[100] = "";
    char descripcion_temp[256] = "";
    int tiene_titulo = 0;
    int tiene_descripcion = 0;
    
    while (fgets(linea, sizeof(linea), archivo) && num_notas < max_notas) {
        // Eliminar el salto de línea y espacios en blanco
        linea[strcspn(linea, "\n\r")] = 0;
        
        // Ignorar líneas vacías
        if (strlen(linea) == 0) {
            continue;
        }
        
        if (strcmp(linea, SEPARADOR_NOTA) == 0) {
            // Si teníamos una nota completa, la agregamos
            if (leyendo_nota && tiene_titulo && tiene_descripcion) {
                strcpy(notas[num_notas].titulo, titulo_temp);
                strcpy(notas[num_notas].descripcion, descripcion_temp);
                num_notas++;
            }
            
            // Iniciar nueva nota
            leyendo_nota = 1;
            titulo_temp[0] = '\0';
            descripcion_temp[0] = '\0';
            tiene_titulo = 0;
            tiene_descripcion = 0;
            continue;
        }
        
        if (leyendo_nota) {
            if (strncmp(linea, PREFIJO_TITULO, strlen(PREFIJO_TITULO)) == 0) {
                strcpy(titulo_temp, linea + strlen(PREFIJO_TITULO));
                tiene_titulo = 1;
            } else if (strncmp(linea, PREFIJO_DESCRIPCION, strlen(PREFIJO_DESCRIPCION)) == 0) {
                strcpy(descripcion_temp, linea + strlen(PREFIJO_DESCRIPCION));
                tiene_descripcion = 1;
            }
        }
    }
    
    // Agregar la última nota si está completa
    if (leyendo_nota && tiene_titulo && tiene_descripcion && num_notas < max_notas) {
        strcpy(notas[num_notas].titulo, titulo_temp);
        strcpy(notas[num_notas].descripcion, descripcion_temp);
        num_notas++;
    }
    
    fclose(archivo);
    return num_notas;
}

// Función para eliminar una nota del archivo
int eliminar_nota_del_archivo(const char* titulo) {
    if (!titulo) {
        return 0;
    }
    
    char* ruta = obtener_ruta_notas();
    
    // Crear archivo temporal
    FILE* archivo_original = fopen(ruta, "r");
    if (!archivo_original) {
        return 0; // El archivo no existe
    }
    
    char ruta_temp[MAX_PATH];
    strcpy(ruta_temp, ruta);
    char* punto = strrchr(ruta_temp, '.');
    if (punto) {
        strcpy(punto, "_temp.txt");
    } else {
        strcat(ruta_temp, "_temp");
    }
    
    FILE* archivo_temp = fopen(ruta_temp, "w");
    if (!archivo_temp) {
        fclose(archivo_original);
        return 0; // Error al crear archivo temporal
    }
    
    char linea[512];
    int leyendo_nota = 0;
    int nota_a_eliminar = 0;
    char titulo_actual[100] = "";
    char descripcion_actual[256] = "";
    int nota_completa = 0;
    int nota_encontrada = 0;
    
    while (fgets(linea, sizeof(linea), archivo_original)) {
        // Eliminar el salto de línea
        linea[strcspn(linea, "\n\r")] = 0;
        
        // Ignorar líneas vacías
        if (strlen(linea) == 0) {
            continue;
        }
        
        if (strcmp(linea, SEPARADOR_NOTA) == 0) {
            // Si teníamos una nota completa y no era la que queremos eliminar, la escribimos
            if (leyendo_nota && nota_completa && !nota_a_eliminar) {
                fprintf(archivo_temp, "%s\n", SEPARADOR_NOTA);
                fprintf(archivo_temp, "%s%s\n", PREFIJO_TITULO, titulo_actual);
                fprintf(archivo_temp, "%s%s\n", PREFIJO_DESCRIPCION, descripcion_actual);
                fprintf(archivo_temp, "\n");
            }
            
            // Iniciar nueva nota
            leyendo_nota = 1;
            nota_a_eliminar = 0;
            nota_completa = 0;
            titulo_actual[0] = '\0';
            descripcion_actual[0] = '\0';
            continue;
        }
        
        if (leyendo_nota) {
            if (strncmp(linea, PREFIJO_TITULO, strlen(PREFIJO_TITULO)) == 0) {
                strcpy(titulo_actual, linea + strlen(PREFIJO_TITULO));
                if (strcmp(titulo_actual, titulo) == 0) {
                    nota_a_eliminar = 1;
                    nota_encontrada = 1;
                }
            } else if (strncmp(linea, PREFIJO_DESCRIPCION, strlen(PREFIJO_DESCRIPCION)) == 0) {
                strcpy(descripcion_actual, linea + strlen(PREFIJO_DESCRIPCION));
                nota_completa = 1;
            }
        }
    }
    
    // Escribir la última nota si está completa y no es la que queremos eliminar
    if (leyendo_nota && nota_completa && !nota_a_eliminar) {
        fprintf(archivo_temp, "%s\n", SEPARADOR_NOTA);
        fprintf(archivo_temp, "%s%s\n", PREFIJO_TITULO, titulo_actual);
        fprintf(archivo_temp, "%s%s\n", PREFIJO_DESCRIPCION, descripcion_actual);
        fprintf(archivo_temp, "\n");
    }
    
    fclose(archivo_original);
    fclose(archivo_temp);
    
    // Reemplazar el archivo original
    remove(ruta);
    rename(ruta_temp, ruta);
    
    return nota_encontrada; // Retorna 1 si se encontró y eliminó la nota
}

// Función para limpiar el archivo
int limpiar_archivo(void) {
    char* ruta = obtener_ruta_notas();
    
    FILE* archivo = fopen(ruta, "w");
    if (archivo) {
        fclose(archivo);
        return 1;
    }
    return 0;
}

// Función para obtener la ruta del archivo notas.txt (busca en múltiples ubicaciones)
char* obtener_ruta_notas(void) {
    static char ruta_final[MAX_PATH];
    char ruta_ejecutable[MAX_PATH];
    
    // Obtener la ruta del ejecutable actual
    GetModuleFileNameA(NULL, ruta_ejecutable, MAX_PATH);
    
    // Extraer solo el directorio del ejecutable
    strcpy(ruta_final, ruta_ejecutable);
    char* ultima_barra = strrchr(ruta_final, '\\');
    if (ultima_barra) {
        *(ultima_barra + 1) = '\0';
    }
    strcat(ruta_final, ARCHIVO_NOTAS);
    
    // Verificar si existe en la carpeta del ejecutable
    FILE* archivo = fopen(ruta_final, "r");
    if (archivo) {
        fclose(archivo);
        return ruta_final;
    }
    
    // Si no existe, verificar en el directorio actual
    archivo = fopen(ARCHIVO_NOTAS, "r");
    if (archivo) {
        fclose(archivo);
        strcpy(ruta_final, ARCHIVO_NOTAS);
        return ruta_final;
    }
    
    // Si no existe en ningún lado, usar la carpeta del ejecutable
    return ruta_final;
}

// Función para verificar si se puede escribir en el archivo
int verificar_permisos_archivo(void) {
    char* ruta = obtener_ruta_notas();
    
    // Intentar abrir en modo append
    FILE* archivo = fopen(ruta, "a");
    if (archivo) {
        fclose(archivo);
        return 1; // Se puede escribir
    }
    
    // Si no se puede abrir en append, intentar crear nuevo
    archivo = fopen(ruta, "w");
    if (archivo) {
        fclose(archivo);
        return 1; // Se puede escribir
    }
    
    return 0; // No se puede escribir
} 