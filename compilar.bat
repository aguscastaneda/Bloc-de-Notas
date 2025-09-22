@echo off
echo Compilando Bloc de Notas - Dev by Agustin Castaneda...
echo.

REM Verificar si gcc está disponible
gcc --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: gcc no está instalado o no está en el PATH
    echo Por favor, instala MinGW-w64 desde: https://www.mingw-w64.org/
    pause
    exit /b 1
)

REM Compilar directamente sin archivos objeto temporales
echo Compilando proyecto...
gcc -Wall -Wextra -std=c99 src/main.c src/gui.c src/logic.c src/file_ops.c -o notitas_agus_temp.exe -mwindows -lcomctl32
if errorlevel 1 (
    echo ERROR: Error en la compilacion
    pause
    exit /b 1
)

REM Reemplazar el archivo anterior
if exist "notitas_agus.exe" (
    del notitas_agus.exe
)
ren notitas_agus_temp.exe notitas_agus.exe

echo.
echo Compilacion exitosa!
echo El ejecutable se ha creado como: notitas_agus.exe
echo.
echo Para ejecutar la aplicacion, usa: ejecutar.bat
echo.

pause 