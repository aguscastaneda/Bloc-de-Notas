#ifndef GUI_H
#define GUI_H

#include <windows.h>
#include "logic.h"

// IDs de controles
#define ID_BTN_CREAR 1001
#define ID_BTN_ELIMINAR 1002
#define ID_BTN_REFRESCAR 1003
#define ID_EDIT_TITULO 1004
#define ID_EDIT_DESCRIPCION 1005
#define ID_LIST_NOTAS 1006
#define ID_STATIC_TITULO 1007
#define ID_STATIC_DESCRIPCION 1008

// Dimensiones de la ventana
#define WINDOW_WIDTH 900
#define WINDOW_HEIGHT 700

// Funciones de interfaz gráfica
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int crear_ventana_principal(HINSTANCE hInstance, int nCmdShow);
void crear_controles(HWND hwnd);
void actualizar_lista_notas(HWND hwnd);
void mostrar_mensaje(const char* mensaje, const char* titulo);

// Variables globales de la interfaz
extern HWND g_hEditTitulo;
extern HWND g_hEditDescripcion;
extern HWND g_hListNotas;
extern HWND g_hBtnCrear;
extern HWND g_hBtnEliminar;
extern HWND g_hBtnRefrescar;

#endif // GUI_H 