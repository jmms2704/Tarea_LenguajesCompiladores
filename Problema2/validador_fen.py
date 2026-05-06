"""
Problema 2 - Validador de notacion FEN (Forsyth-Edwards Notation)
Lenguaje Python

Valida si una cadena cumple con el formato FEN para describir
posiciones de ajedrez.

Formato FEN: 6 campos separados por espacios
  1. Posicion del tablero (8 filas separadas por /)
  2. Turno: w (blancas) o b (negras)
  3. Enroque: K, Q, k, q combinados o -
  4. Peon al paso: casilla (ej. e3) o -
  5. Medio movimiento: entero >= 0
  6. Movimiento completo: entero >= 1

Ejemplo valido (posicion inicial):
  rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1
"""

import sys


# ------------------------------------------------------------
#  VALIDACION DEL CAMPO 1: Posicion del tablero
# ------------------------------------------------------------

def validar_tablero(tablero):
    """
    Valida la parte de posicion del tablero.
    Debe tener exactamente 8 filas separadas por '/'.
    Cada fila debe sumar 8 cuadros entre piezas y numeros.
    Piezas validas: p, n, b, r, q, k (negras minusculas)
                    P, N, B, R, Q, K (blancas mayusculas)
    """
    filas = tablero.split('/')

    # Debe tener exactamente 8 filas
    if len(filas) != 8:
        print(f"  [ERROR] El tablero tiene {len(filas)} filas, debe tener 8.")
        return False

    piezas_validas = set('pnbrqkPNBRQK')

    for num_fila, fila in enumerate(filas, 1):
        suma = 0
        for caracter in fila:
            if caracter.isdigit():
                # Los digitos deben ser del 1 al 8
                if caracter < '1' or caracter > '8':
                    print(f"  [ERROR] Fila {num_fila}: numero '{caracter}' fuera de rango (1-8).")
                    return False
                suma += int(caracter)
            elif caracter in piezas_validas:
                suma += 1  # Cada pieza ocupa 1 cuadro
            else:
                print(f"  [ERROR] Fila {num_fila}: caracter invalido '{caracter}'.")
                return False

        # Cada fila debe sumar exactamente 8
        if suma != 8:
            print(f"  [ERROR] Fila {num_fila}: suma {suma}, debe ser 8.")
            return False

    return True


# ------------------------------------------------------------
#  VALIDACION DEL CAMPO 2: Turno
# ------------------------------------------------------------

def validar_turno(turno):
    """El turno debe ser 'w' (blancas) o 'b' (negras)."""
    if turno not in ('w', 'b'):
        print(f"  [ERROR] Turno invalido: '{turno}'. Debe ser 'w' o 'b'.")
        return False
    return True


# ------------------------------------------------------------
#  VALIDACION DEL CAMPO 3: Enroque
# ------------------------------------------------------------

def validar_enroque(enroque):
    """
    Derecho de enroque.
    Puede ser '-' (nadie puede enrocar) o combinacion de K, Q, k, q.
    K = rey blanco lado rey, Q = rey blanco lado dama
    k = rey negro lado rey, q = rey negro lado dama
    Maximo 4 caracteres, sin repetidos.
    """
    if enroque == '-':
        return True

    if len(enroque) > 4:
        print(f"  [ERROR] Enroque muy largo: '{enroque}'.")
        return False

    permitidos = set('KQkq')
    for c in enroque:
        if c not in permitidos:
            print(f"  [ERROR] Enroque: caracter invalido '{c}'.")
            return False

    # Verificar que no haya repetidos
    if len(enroque) != len(set(enroque)):
        print(f"  [ERROR] Enroque: caracteres repetidos en '{enroque}'.")
        return False

    return True


# ------------------------------------------------------------
#  VALIDACION DEL CAMPO 4: Peon al paso
# ------------------------------------------------------------

def validar_al_paso(al_paso):
    """
    Casilla de peon al paso.
    Puede ser '-' o una casilla como 'e3', 'a6', 'h3', etc.
    Columna: a-h (minuscula)
    Fila: 1-8 (pero en la practica solo 3 o 6 son validas, aunque
          el estandar FEN permite otras)
    """
    if al_paso == '-':
        return True

    if len(al_paso) != 2:
        print(f"  [ERROR] Peon al paso: '{al_paso}' debe ser '-' o casilla de 2 caracteres.")
        return False

    columna = al_paso[0]
    fila = al_paso[1]

    if columna < 'a' or columna > 'h':
        print(f"  [ERROR] Peon al paso: columna '{columna}' invalida (debe ser a-h).")
        return False

    if fila < '1' or fila > '8':
        print(f"  [ERROR] Peon al paso: fila '{fila}' invalida (debe ser 1-8).")
        return False

    return True


# ------------------------------------------------------------
#  VALIDACION DEL CAMPO 5: Medio movimiento
# ------------------------------------------------------------

def validar_medio_movimiento(medio):
    """Contador de medio movimiento. Debe ser entero >= 0."""
    if not medio.isdigit():
        print(f"  [ERROR] Medio movimiento: '{medio}' no es un numero entero.")
        return False
    return True


# ------------------------------------------------------------
#  VALIDACION DEL CAMPO 6: Movimiento completo
# ------------------------------------------------------------

def validar_movimiento_completo(movimiento):
    """Numero de movimiento completo. Debe ser entero >= 1."""
    if not movimiento.isdigit():
        print(f"  [ERROR] Movimiento completo: '{movimiento}' no es un numero entero.")
        return False
    if int(movimiento) < 1:
        print(f"  [ERROR] Movimiento completo: '{movimiento}' debe ser >= 1.")
        return False
    return True


# ------------------------------------------------------------
#  FUNCION PRINCIPAL DE VALIDACION
# ------------------------------------------------------------

def validar_fen(cadena):
    """
    Valida una cadena en formato FEN.
    Retorna True si es valida, False en caso contrario.
    Muestra mensajes detallados de cada campo.
    """
    print(f"\n  Cadena FEN: '{cadena}'")
    print("  " + "-" * 50)

    # Dividir por espacios
    campos = cadena.strip().split(' ')

    # FEN debe tener exactamente 6 campos
    if len(campos) != 6:
        print(f"  [ERROR] La cadena tiene {len(campos)} campos, debe tener 6.")
        print("  Formato: tablero turno enroque al_paso medio_mov mov_completo")
        return False

    tablero, turno, enroque, al_paso, medio, movimiento = campos

    # Validar cada campo en orden
    print("  Validando campo 1: Posicion del tablero...")
    if not validar_tablero(tablero):
        return False
    print("    > OK")

    print("  Validando campo 2: Turno...")
    if not validar_turno(turno):
        return False
    print("    > OK")

    print("  Validando campo 3: Enroque...")
    if not validar_enroque(enroque):
        return False
    print("    > OK")

    print("  Validando campo 4: Peon al paso...")
    if not validar_al_paso(al_paso):
        return False
    print("    > OK")

    print("  Validando campo 5: Medio movimiento...")
    if not validar_medio_movimiento(medio):
        return False
    print("    > OK")

    print("  Validando campo 6: Movimiento completo...")
    if not validar_movimiento_completo(movimiento):
        return False
    print("    > OK")

    return True


# ------------------------------------------------------------
#  PROGRAMA PRINCIPAL
# ------------------------------------------------------------

def main():
    print("=" * 55)
    print("    VALIDADOR DE NOTACION FEN")
    print("    Forsyth-Edwards Notation")
    print("=" * 55)
    print()
    print("  Formato: tablero turno enroque al_paso medio mov")
    print("  Ejemplo: rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1")
    print()

    while True:
        print("  Opciones:")
        print("    1. Ingresar cadena FEN manualmente")
        print("    2. Probar casos de ejemplo")
        print("    3. Salir")
        print()

        opcion = input("  Seleccione una opcion (1-3): ").strip()

        if opcion == '1':
            print()
            cadena = input("  Ingrese la cadena FEN: ").strip()
            if validar_fen(cadena):
                print("\n  *** LA CADENA FEN ES VALIDA ***\n")
            else:
                print("\n  *** LA CADENA FEN ES INVALIDA ***\n")

        elif opcion == '2':
            ejemplos = [
                # Validos
                ("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", True),
                ("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1", True),
                ("8/8/8/4p1K1/2k1P3/8/8/8 b - - 0 1", True),
                # Invalidos
                ("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0", False),
                ("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1", False),
                ("rnbqkbnr/ppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", False),
            ]

            print("\n  === EJEMPLOS DE PRUEBA ===\n")
            for i, (cadena, esperado) in enumerate(ejemplos, 1):
                print(f"  --- Prueba {i} (debe ser {'VALIDA' if esperado else 'INVALIDA'}) ---")
                resultado = validar_fen(cadena)
                if resultado:
                    print("\n  *** LA CADENA FEN ES VALIDA ***\n")
                else:
                    print("\n  *** LA CADENA FEN ES INVALIDA ***\n")
                print()

        elif opcion == '3':
            print("\n  Saliendo...")
            break

        else:
            print("\n  Opcion invalida. Intente de nuevo.\n")

        input("  Presione Enter para continuar...")
        print("\n" + "=" * 55 + "\n")


if __name__ == "__main__":
    main()