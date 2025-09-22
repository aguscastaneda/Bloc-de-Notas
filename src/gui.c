#include "gui.h"
#include "file_ops.h"
#include <stdio.h>
#include <string.h>
#include <commctrl.h>

// Variables globales de la interfaz
HWND g_hEditTitulo;
HWND g_hEditDescripcion;
HWND g_hListNotas;
HWND g_hBtnCrear;
HWND g_hBtnEliminar;
HWND g_hBtnRefrescar;

// Función para mostrar mensajes
void mostrar_mensaje(const char* mensaje, const char* titulo) {
    MessageBoxA(NULL, mensaje, titulo, MB_OK | MB_ICONINFORMATION);
}

// Función para crear la ventana principal
int crear_ventana_principal(HINSTANCE hInstance, int nCmdShow) {
    // Registrar la clase de ventana
    const char CLASS_NAME[] = "BlocNotasWindow";
    
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    
    RegisterClassA(&wc);
    
    // Crear la ventana
    HWND hwnd = CreateWindowExA(
        0,                          // Estilo extendido opcional
        CLASS_NAME,                 // Nombre de la clase de ventana
        "Notitas Agus - Gestor de Tareas", // Texto de la ventana
        WS_OVERLAPPEDWINDOW,       // Estilo de ventana
        CW_USEDEFAULT, CW_USEDEFAULT, // Posición
        WINDOW_WIDTH, WINDOW_HEIGHT,   // Tamaño
        NULL,       // Ventana padre
        NULL,       // Menú
        hInstance,  // Instancia
        NULL        // Datos adicionales
    );
    
    if (hwnd == NULL) {
        return 0;
    }
    
    // Crear los controles
    crear_controles(hwnd);
    
    // Mostrar la ventana
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    return 1;
}

// Función para crear los controles de la interfaz
void crear_controles(HWND hwnd) {
    // Crear título principal
    CreateWindowA("STATIC", "Notitas Agus", WS_VISIBLE | WS_CHILD | SS_CENTER,
                  20, 20, 860, 30, hwnd, (HMENU)ID_STATIC_TITULO, NULL, NULL);
    
    // Crear etiquetas con mejor espaciado
    CreateWindowA("STATIC", "Titulo:", WS_VISIBLE | WS_CHILD,
                  30, 70, 80, 25, hwnd, (HMENU)ID_STATIC_TITULO, NULL, NULL);
    
    CreateWindowA("STATIC", "Descripcion:", WS_VISIBLE | WS_CHILD,
                  30, 110, 90, 25, hwnd, (HMENU)ID_STATIC_DESCRIPCION, NULL, NULL);
    
    // Crear campos de texto más grandes y mejor posicionados
    g_hEditTitulo = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
                                  130, 70, 400, 25, hwnd, (HMENU)ID_EDIT_TITULO, NULL, NULL);
    
    g_hEditDescripcion = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL,
                                       130, 110, 400, 100, hwnd, (HMENU)ID_EDIT_DESCRIPCION, NULL, NULL);
    
    // Crear botones más grandes y mejor espaciados
    g_hBtnCrear = CreateWindowA("BUTTON", "Crear Nota", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                550, 70, 120, 35, hwnd, (HMENU)ID_BTN_CREAR, NULL, NULL);
    
    g_hBtnEliminar = CreateWindowA("BUTTON", "Eliminar Nota", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                   550, 115, 120, 35, hwnd, (HMENU)ID_BTN_ELIMINAR, NULL, NULL);
    
    g_hBtnRefrescar = CreateWindowA("BUTTON", "Actualizar", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                                    550, 160, 120, 35, hwnd, (HMENU)ID_BTN_REFRESCAR, NULL, NULL);
    
    // Crear separador visual
    CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_ETCHEDHORZ,
                  20, 230, 860, 2, hwnd, (HMENU)ID_STATIC_DESCRIPCION, NULL, NULL);
    
    // Crear etiqueta para la lista
    CreateWindowA("STATIC", "Mis Notas:", WS_VISIBLE | WS_CHILD,
                  30, 250, 100, 25, hwnd, (HMENU)ID_STATIC_DESCRIPCION, NULL, NULL);
    
    // Crear lista de notas más grande
    g_hListNotas = CreateWindowA("LISTBOX", "", WS_VISIBLE | WS_CHILD | WS_BORDER | LBS_NOTIFY | WS_VSCROLL,
                                 30, 280, 840, 380, hwnd, (HMENU)ID_LIST_NOTAS, NULL, NULL);
    
    // Actualizar la lista de notas
    actualizar_lista_notas(hwnd);
}

// Función para actualizar la lista de notas
void actualizar_lista_notas(HWND hwnd) {
    // Limpiar la lista
    SendMessageA(g_hListNotas, LB_RESETCONTENT, 0, 0);
    
    // Leer notas del archivo
    Nota notas[MAX_NOTAS];
    int num_notas = leer_notas(notas, MAX_NOTAS);
    
    // Agregar cada nota a la lista con mejor formato
    for (int i = 0; i < num_notas; i++) {
        char item_text[500];
        // Formato más atractivo: "📝 Título: [título] | Descripción: [descripción]"
        snprintf(item_text, sizeof(item_text), "📝 %s | %s", 
                notas[i].titulo, notas[i].descripcion);
        SendMessageA(g_hListNotas, LB_ADDSTRING, 0, (LPARAM)item_text);
    }
}

// Función para obtener el texto de un control
void obtener_texto_control(HWND hControl, char* buffer, int max_len) {
    GetWindowTextA(hControl, buffer, max_len);
}

// Función para establecer el texto de un control
void establecer_texto_control(HWND hControl, const char* texto) {
    SetWindowTextA(hControl, texto);
}

// Procedimiento de ventana
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_BTN_CREAR: {
                    char titulo[100];
                    char descripcion[256];
                    
                    obtener_texto_control(g_hEditTitulo, titulo, sizeof(titulo));
                    obtener_texto_control(g_hEditDescripcion, descripcion, sizeof(descripcion));
                    
                    if (strlen(titulo) == 0) {
                        mostrar_mensaje("Por favor, ingresa un titulo para tu nota.", "Campo Requerido");
                        break;
                    }
                    
                    if (crear_nota(titulo, descripcion)) {
                        mostrar_mensaje("¡Nota creada exitosamente! Tu tarea ha sido guardada.", "¡Éxito!");
                        establecer_texto_control(g_hEditTitulo, "");
                        establecer_texto_control(g_hEditDescripcion, "");
                        actualizar_lista_notas(hwnd);
                    } else {
                        mostrar_mensaje("Error al crear la nota. Verifica que tienes permisos de escritura en la carpeta.", "Error");
                    }
                    break;
                }
                
                case ID_BTN_ELIMINAR: {
                    int selected_index = SendMessageA(g_hListNotas, LB_GETCURSEL, 0, 0);
                    if (selected_index == LB_ERR) {
                        mostrar_mensaje("Por favor, selecciona una nota de la lista para eliminar.", "Selección Requerida");
                        break;
                    }
                    
                    // Obtener el texto de la nota seleccionada
                    char item_text[400];
                    SendMessageA(g_hListNotas, LB_GETTEXT, selected_index, (LPARAM)item_text);
                    
                    // Extraer el título (hasta el primer guión)
                    char titulo[100];
                    char* guion = strchr(item_text, '-');
                    if (guion) {
                        int len = guion - item_text;
                        strncpy(titulo, item_text, len);
                        titulo[len] = '\0';
                        // Eliminar espacios al final
                        while (len > 0 && titulo[len-1] == ' ') {
                            titulo[--len] = '\0';
                        }
                    } else {
                        strcpy(titulo, item_text);
                    }
                    
                    if (eliminar_nota(titulo)) {
                        mostrar_mensaje("¡Nota eliminada exitosamente! La tarea ha sido removida.", "¡Eliminada!");
                        actualizar_lista_notas(hwnd);
                    } else {
                        mostrar_mensaje("Error al eliminar la nota. Verifica que la nota existe.", "Error");
                    }
                    break;
                }
                
                case ID_BTN_REFRESCAR:
                    actualizar_lista_notas(hwnd);
                    break;
            }
            break;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
} 