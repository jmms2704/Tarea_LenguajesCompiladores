"""
Problema 1 - Lenguaje Python
Genera coeficientes de (x+1)^n usando Triangulo de Pascal
con listas (memoria dinamica), evalua el polinomio paso a paso,
mide tiempo para n=100 y escribe resultado en archivo.

Ejecutar: python pascal.py
"""

import time
import sys


def generar_coeficientes(n):
    """
    Genera los coeficientes de (x+1)^n usando el Triangulo de Pascal.
    La lista se crea dinamicamente (memoria gestionada por Python).
    """
    if n < 0:
        raise ValueError("n debe ser un entero no negativo.")
    
    # Crear lista dinamica de tamano n+1
    coef = [0] * (n + 1)
    coef[0] = 1  # Fila 0: [1]
    
    # Construir el triangulo fila por fila
    for i in range(1, n + 1):
        for j in range(i, 0, -1):
            coef[j] = coef[j] + coef[j - 1]
    
    return coef


def mostrar_polinomio(coef, n):
    """Muestra el polinomio en formato legible."""
    print(f"Polinomio (x+1)^{n} = ", end="")
    
    terminos = []
    for k in range(n + 1):
        exponente = n - k
        c = coef[k]
        
        if c == 0:
            continue
        
        if exponente == 0:
            terminos.append(f"{c}")
        elif exponente == 1:
            if c == 1:
                terminos.append("x")
            else:
                terminos.append(f"{c}x")
        else:
            if c == 1:
                terminos.append(f"x^{exponente}")
            else:
                terminos.append(f"{c}x^{exponente}")
    
    print(" + ".join(terminos))
    print()


def evaluar_polinomio(coef, n, x):
    """Evalua el polinomio en x, mostrando cada paso."""
    resultado = 0.0
    
    print(f"Evaluacion de ({x} + 1)^{n} paso a paso:")
    print(f"{'k':<5} {'Coeficiente':<25} {'x^(n-k)':<25} {'Termino':<25}")
    print("-" * 80)
    
    for k in range(n + 1):
        exponente = n - k
        potencia = x ** exponente
        termino = coef[k] * potencia
        
        print(f"{k:<5} {coef[k]:<25} {potencia:<25} {termino:<25}")
        
        resultado += termino
    
    print("-" * 80)
    print(f"Resultado final: ({x} + 1)^{n} = {resultado}")
    print(f"Verificacion: {x + 1}^{n} = {(x + 1) ** n}")
    print()
    
    return resultado


def benchmark_n100(archivo_salida, lenguaje):
    """Mide el tiempo para n=100 y escribe en archivo."""
    print(f"\n=== MIDIENDO TIEMPO PARA n=100 (sin salida detallada) ===")
    
    inicio = time.perf_counter()
    
    coef = generar_coeficientes(100)
    x = 2.0
    n = 100
    resultado = 0.0
    for k in range(n + 1):
        exponente = n - k
        resultado += coef[k] * (x ** exponente)
    
    fin = time.perf_counter()
    tiempo = fin - inicio
    
    print(f"Tiempo ({lenguaje}) para n=100: {tiempo:.6f} segundos")
    print(f"Resultado de (2+1)^100 = {resultado}")
    
    with open(archivo_salida, 'a', encoding='utf-8') as f:
        f.write(f"Lenguaje {lenguaje}: {tiempo:.6f} segundos (n=100)\n")


def main():
    """Funcion principal."""
    print("=" * 45)
    print("  GENERADOR DE POLINOMIOS (x+1)^n")
    print("  Triangulo de Pascal - Lenguaje Python")
    print("=" * 45)
    print()
    
    try:
        n = int(input("Ingrese el valor de n (entero no negativo): "))
        if n < 0:
            print("Error: n debe ser no negativo.", file=sys.stderr)
            sys.exit(1)
        
        x = float(input("Ingrese el valor de x: "))
        print()
        
        coef = generar_coeficientes(n)
        mostrar_polinomio(coef, n)
        evaluar_polinomio(coef, n, x)
        
        with open("../resultados.txt", 'w', encoding='utf-8') as f:
            f.write("Resultados de tiempo - Problema 1\n")
            f.write("====================================\n")
        
        benchmark_n100("../resultados.txt", "Python")
        
        print("\nResultados guardados en 'resultados.txt'.")
        
        input("\nPresione Enter para salir...")
        
    except ValueError as e:
        print(f"Error: Entrada invalida. {e}", file=sys.stderr)
        sys.exit(1)
    except KeyboardInterrupt:
        print("\nPrograma interrumpido.")
        sys.exit(0)


if __name__ == "__main__":
    main()