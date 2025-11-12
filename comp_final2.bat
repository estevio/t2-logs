@echo off
chcp 65001 >nul
title Tarea 2 - TODOS los Experimentos
color 0A

echo ========================================
echo    TAREA 2 - TODOS LOS EXPERIMENTOS
echo ========================================
echo.

echo [1/4] Compilando version completa...
g++ -std=c++17 -w -O0 -Iinclude -o main_completo_final.exe ^
src/autocomplete.cpp ^
src/descend.cpp ^
src/insert.cpp ^
src/update_priority.cpp ^
src/experimentador.cpp ^
src/main_final.cpp ^
tests/misc.cpp ^
tests/tinsert.cpp ^
tests/tupdate.cpp

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Compilacion fallida!
    pause
    exit /b 1
)

echo [2/4] Verificando archivos...
if not exist words.txt (
    echo ERROR: No se encuentra words.txt
    pause
    exit /b 1
)

echo [3/4] Ejecutando TODOS los experimentos...
echo ========================================
echo    TAREA 2 - RESULTADOS COMPLETOS
echo ========================================
main_completo_final.exe

echo [4/4] Finalizado!
echo.
echo Se ejecutaron todos los experimentos:
echo - 4.1 Consumo de memoria
echo - 4.2 Tiempo de insercion  
echo - 4.3 Autocompletado
echo.
pause