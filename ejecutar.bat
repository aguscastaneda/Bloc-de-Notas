@echo off
echo Ejecutando Bloc de Notas - Tareas Personales...
echo.

REM Verificar si el ejecutable existe
if not exist "notitas_agus.exe" (
    echo ERROR: El archivo notitas_agus.exe no existe
    echo Por favor, compila el proyecto primero usando: compilar.bat
    pause
    exit /b 1
)

REM Ejecutar la aplicación
echo Iniciando la aplicación...
start notitas_agus.exe

echo.
echo La aplicación se está ejecutando...
echo Cierra esta ventana cuando termines.
pause 