#!/bin/bash
echo "============================================"
echo "  Instalando Problema 3 - Traductor C"
echo "============================================"
if ! command -v gcc &> /dev/null; then
    echo "[ERROR] gcc no encontrado."
    exit 1
fi
echo "[OK] gcc encontrado."
echo "Compilando traductor.c..."
gcc -o traductor traductor.c
if [ $? -eq 0 ]; then
    echo "[OK] Compilacion exitosa."
    echo "Para ejecutar: ./traductor"
else
    echo "[ERROR] Fallo la compilacion."
fi