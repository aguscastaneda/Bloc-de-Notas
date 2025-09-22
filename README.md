# Bloc de Notas - Tareas Personales

Una aplicación de escritorio desarrollada en C para Windows que permite gestionar tareas personales mediante una interfaz gráfica simple, almacenando la información en un archivo de texto.

## 🎯 Características

- ✅ **Crear nuevas tareas** con título y descripción
- ✅ **Leer/Listar tareas** existentes
- ✅ **Eliminar tareas** específicas
- ✅ **Interfaz gráfica** desarrollada con WinAPI
- ✅ **Persistencia de datos** en archivo `notas.txt`
- ✅ **Interfaz intuitiva** y fácil de usar

## 📁 Estructura del Proyecto

```
BlocNotas/
├── src/
│   ├── main.c               # Punto de entrada de la aplicación
│   ├── gui.c / gui.h        # Interfaz gráfica (ventanas, botones, etc.)
│   ├── file_ops.c / file_ops.h  # Manejo de archivo de tareas
│   └── logic.c / logic.h    # Lógica de negocio (crear, eliminar, etc.)
├── notas.txt                # Archivo de almacenamiento de tareas
├── makefile                 # Compilador automatizado
└── readme.md                # Documentación técnica
```

## 🧠 Lógica del Proyecto

### Estructura de datos:
```c
typedef struct {
    char titulo[100];
    char descripcion[256];
} Nota;
```

### Formato del archivo `notas.txt`:
```
---NOTA---
Título: Ir al médico
Descripción: Turno 14:00 con la Dra. García

---NOTA---
Título: Estudiar
Descripción: Preparar tema de punteros para examen de C
```

## 🛠️ Requisitos del Sistema

- **Sistema Operativo**: Windows 10/11
- **Compilador**: MinGW-w64 (gcc)
- **Librerías**: WinAPI (incluidas en Windows)

## 🚀 Instalación y Compilación

### 1. Instalar MinGW-w64
Descarga e instala MinGW-w64 desde: https://www.mingw-w64.org/

### 2. Clonar o descargar el proyecto
```bash
git clone <url-del-repositorio>
cd bloc-notas
```

### 3. Compilar el proyecto

**Opción A: Usando scripts de Windows (Recomendado)**
```cmd
compilar.bat
```

**Opción B: Usando Makefile (requiere make instalado)**
```bash
make
```

### 4. Ejecutar la aplicación
```cmd
ejecutar.bat
```

O directamente:
```cmd
notitas_agus.exe
```

## 📋 Comandos Disponibles

### Scripts de Windows:
- `compilar.bat` - Compilar el proyecto
- `ejecutar.bat` - Ejecutar la aplicación
- `limpiar.bat` - Limpiar archivos generados

## 🎮 Uso de la Aplicación

### Crear una Nueva Nota:
1. Escribe el título en el campo "Título"
2. Escribe la descripción en el campo "Descripción"
3. Haz clic en "Crear Nota"

### Eliminar una Nota:
1. Selecciona la nota de la lista
2. Haz clic en "Eliminar Nota"
3. Confirma la eliminación

### Refrescar la Lista:
- Haz clic en "Refrescar" para actualizar la lista de notas

## 🔧 Funcionalidades CRUD

### ✅ Crear Nota
- Ingresar título y descripción
- Guardar al final del archivo `notas.txt`
- Validación de datos de entrada

### ✅ Leer Notas
- Leer el archivo línea por línea
- Mostrar en la interfaz gráfica
- Formato legible para el usuario

### ✅ Eliminar Nota
- Buscar por título
- Crear un archivo temporal sin la nota eliminada
- Reemplazar el archivo original

## 🐛 Solución de Problemas

### Error de compilación:
- Verifica que MinGW esté instalado correctamente
- Asegúrate de que las variables de entorno estén configuradas

### Error al ejecutar:
- Verifica que el archivo `notas.txt` tenga permisos de escritura
- Asegúrate de que no haya otro proceso usando el archivo

### La aplicación no se muestra:
- Verifica que estés ejecutando en Windows
- Comprueba que las librerías de WinAPI estén disponibles

## 📝 Notas Técnicas

- **Lenguaje**: C (C99)
- **API**: Windows API (WinAPI)
- **Almacenamiento**: Archivo de texto plano
- **Interfaz**: Ventana nativa de Windows
- **Compilación**: Makefile con MinGW

## 🔮 Futuras Mejoras

- [ ] Actualizar tareas existentes
- [ ] Búsqueda de tareas
- [ ] Categorización de tareas
- [ ] Fechas de vencimiento
- [ ] Exportar/Importar datos
- [ ] Tema oscuro/claro
- [ ] Notificaciones

## 📄 Licencia

Este proyecto es de código abierto y está disponible bajo la licencia MIT.

## 👨‍💻 Autor

Desarrollado como proyecto educativo para aprender programación en C y desarrollo de aplicaciones de escritorio con WinAPI.

---

**¡Disfruta organizando tus tareas personales!** 📝✨ 