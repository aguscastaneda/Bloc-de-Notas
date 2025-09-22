#include <windows.h>
#include "gui.h"
#include "file_ops.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Inicializar el archivo de notas si no existe
    if (!crear_archivo_si_no_existe()) {
        MessageBoxA(NULL, "Error al crear el archivo de notas.", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    // Crear la ventana principal
    if (!crear_ventana_principal(hInstance, nCmdShow)) {
        MessageBoxA(NULL, "Error al crear la ventana principal.", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    // Bucle de mensajes
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return (int)msg.wParam;
} 