@echo off
echo Limpiando archivos generados...
echo.

REM Eliminar ejecutable
if exist "notitas_agus.exe" (
    del notitas_agus.exe
    echo Ejecutable eliminado.
)

REM Eliminar archivo temporal si existe
if exist "temp_notas.txt" (
    del temp_notas.txt
    echo Archivo temporal eliminado.
)

echo.
echo Limpieza completada.
pause 