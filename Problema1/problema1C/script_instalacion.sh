#!/bin/bash
echo "============================================"
echo "  Instalando Problema 1 - Lenguaje C"
echo "============================================"
if ! command -v gcc &> /dev/null; then
    echo "[ERROR] gcc no encontrado."
    echo "  Instalar MinGW o Dev-C++"
    exit 1
fi
echo "[OK] gcc encontrado."
echo "Compilando pascal.c..."
gcc -o pascal pascal.c -lm
if [ $? -eq 0 ]; then
    echo "[OK] Compilacion exitosa."
    echo "Para ejecutar: ./pascal"
else
    echo "[ERROR] Fallo la compilacion."
    exit 1
fi