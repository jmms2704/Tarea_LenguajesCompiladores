/*
 * Problema 3 - Traductor de palabras reservadas de C a español
 * Lenguaje C
 *
 * Lee un archivo de codigo fuente C, lo carga en memoria dinamica,
 * detecta palabras reservadas y las traduce a español.
 *
 * Compilar: gcc -o traductor traductor.c
 * Ejecutar: ./traductor
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PALABRA 50
#define MAX_RESERVADAS 30

/*
 * Estructura para el diccionario de palabras reservadas.
 * Guarda la palabra en C y su traduccion al español.
 */
typedef struct {
    char c[MAX_PALABRA];
    char espanol[MAX_PALABRA];
} Traduccion;

/*
 * Estructura para almacenar el contenido del archivo
 * cargado en memoria dinamica.
 */
typedef struct {
    char *contenido;
    long tamano;
} ArchivoC;

/*
 * Diccionario de palabras reservadas de C.
 * Se almacena como arreglo estatico por simplicidad,
 * pero el archivo SI se carga en memoria dinamica.
 */
Traduccion diccionario[MAX_RESERVADAS];
int total_reservadas = 0;

/*
 * Inicializa el diccionario con las palabras reservadas
 * de C y su traduccion al español.
 */
void inicializar_diccionario() {
    total_reservadas = 0;

    /* Tipos de datos */
    strcpy(diccionario[total_reservadas].c, "int");
    strcpy(diccionario[total_reservadas].espanol, "entero");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "float");
    strcpy(diccionario[total_reservadas].espanol, "flotante");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "double");
    strcpy(diccionario[total_reservadas].espanol, "doble");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "char");
    strcpy(diccionario[total_reservadas].espanol, "caracter");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "void");
    strcpy(diccionario[total_reservadas].espanol, "vacio");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "long");
    strcpy(diccionario[total_reservadas].espanol, "largo");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "short");
    strcpy(diccionario[total_reservadas].espanol, "corto");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "unsigned");
    strcpy(diccionario[total_reservadas].espanol, "nosignado");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "signed");
    strcpy(diccionario[total_reservadas].espanol, "signado");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "const");
    strcpy(diccionario[total_reservadas].espanol, "constante");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "static");
    strcpy(diccionario[total_reservadas].espanol, "estatico");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "extern");
    strcpy(diccionario[total_reservadas].espanol, "externo");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "struct");
    strcpy(diccionario[total_reservadas].espanol, "estructura");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "typedef");
    strcpy(diccionario[total_reservadas].espanol, "tipodefinido");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "sizeof");
    strcpy(diccionario[total_reservadas].espanol, "tamanode");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "enum");
    strcpy(diccionario[total_reservadas].espanol, "enumeracion");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "union");
    strcpy(diccionario[total_reservadas].espanol, "union");
    total_reservadas++;

    /* Estructuras de control */
    strcpy(diccionario[total_reservadas].c, "if");
    strcpy(diccionario[total_reservadas].espanol, "si");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "else");
    strcpy(diccionario[total_reservadas].espanol, "sino");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "while");
    strcpy(diccionario[total_reservadas].espanol, "mientras");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "for");
    strcpy(diccionario[total_reservadas].espanol, "para");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "do");
    strcpy(diccionario[total_reservadas].espanol, "hacer");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "switch");
    strcpy(diccionario[total_reservadas].espanol, "segun");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "case");
    strcpy(diccionario[total_reservadas].espanol, "caso");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "default");
    strcpy(diccionario[total_reservadas].espanol, "defecto");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "break");
    strcpy(diccionario[total_reservadas].espanol, "romper");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "continue");
    strcpy(diccionario[total_reservadas].espanol, "continuar");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "return");
    strcpy(diccionario[total_reservadas].espanol, "retornar");
    total_reservadas++;

    strcpy(diccionario[total_reservadas].c, "goto");
    strcpy(diccionario[total_reservadas].espanol, "irsalto");
    total_reservadas++;
}

/*
 * Carga un archivo de texto completo en memoria dinamica.
 * Abre el archivo, calcula su tamano, reserva memoria con malloc,
 * lee todo el contenido y lo guarda.
 *
 * Retorna: puntero a estructura ArchivoC con el contenido cargado.
 * En caso de error, retorna NULL.
 */
ArchivoC *cargar_archivo(const char *nombre_archivo) {
    FILE *archivo;
    ArchivoC *ac;
    long tamano;

    /* Abre el archivo en modo lectura */
    archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        fprintf(stderr, "  [ERROR] No se pudo abrir el archivo '%s'.\n", nombre_archivo);
        return NULL;
    }

    /* Calcula el tamano del archivo */
    fseek(archivo, 0, SEEK_END);
    tamano = ftell(archivo);
    rewind(archivo);

    if (tamano <= 0) {
        fprintf(stderr, "  [ERROR] El archivo '%s' esta vacio.\n", nombre_archivo);
        fclose(archivo);
        return NULL;
    }

    /* Reserva memoria dinamica para la estructura */
    ac = (ArchivoC *)malloc(sizeof(ArchivoC));
    if (ac == NULL) {
        fprintf(stderr, "  [ERROR] No se pudo asignar memoria para la estructura.\n");
        fclose(archivo);
        return NULL;
    }

    /* Reserva memoria dinamica para el contenido (+1 para '\0') */
    ac->contenido = (char *)malloc((tamano + 1) * sizeof(char));
    if (ac->contenido == NULL) {
        fprintf(stderr, "  [ERROR] No se pudo asignar memoria para el contenido.\n");
        free(ac);
        fclose(archivo);
        return NULL;
    }

    /* Lee todo el contenido del archivo */
    ac->tamano = fread(ac->contenido, sizeof(char), tamano, archivo);
    ac->contenido[ac->tamano] = '\0';  /* Terminador de cadena */

    fclose(archivo);

    printf("  [OK] Archivo '%s' cargado en memoria dinamica.\n", nombre_archivo);
    printf("  Tamano: %ld bytes\n", ac->tamano);

    return ac;
}

/*
 * Verifica si una palabra esta en el diccionario de reservadas.
 * Si la encuentra, retorna su traduccion al español.
 * Si no, retorna NULL.
 */
char *buscar_traduccion(const char *palabra) {
    int i;
    for (i = 0; i < total_reservadas; i++) {
        if (strcmp(palabra, diccionario[i].c) == 0) {
            return diccionario[i].espanol;
        }
    }
    return NULL;
}

/*
 * Verifica si un caracter es un separador de palabras en C.
 */
int es_separador(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
            c == '(' || c == ')' || c == '{' || c == '}' ||
            c == '[' || c == ']' || c == ';' || c == ',' ||
            c == '+' || c == '-' || c == '*' || c == '/' ||
            c == '%' || c == '=' || c == '<' || c == '>' ||
            c == '!' || c == '&' || c == '|' || c == '^' ||
            c == '~' || c == '.' || c == ':' || c == '?');
}

/*
 * Traduce las palabras reservadas encontradas en el contenido.
 * Recorre caracter por caracter detectando palabras completas
 * y las reemplaza por su equivalente en español.
 *
 * Retorna una nueva cadena en memoria dinamica con el texto traducido.
 */
char *traducir_contenido(const char *original, long tamano) {
    char *traducido;
    char palabra[MAX_PALABRA];
    int i, j, k, len_palabra;
    int dentro_palabra;

    /* Reserva memoria para el texto traducido (maximo el doble por si acaso) */
    traducido = (char *)malloc((tamano * 2 + 1) * sizeof(char));
    if (traducido == NULL) {
        fprintf(stderr, "  [ERROR] No se pudo asignar memoria para la traduccion.\n");
        return NULL;
    }

    i = 0;  /* Indice en el texto original */
    j = 0;  /* Indice en el texto traducido */
    len_palabra = 0;
    dentro_palabra = 0;

    while (original[i] != '\0') {
        if (!es_separador(original[i]) && !dentro_palabra) {
            /* Inicio de una posible palabra */
            dentro_palabra = 1;
            len_palabra = 0;
            palabra[len_palabra++] = original[i];
        } else if (!es_separador(original[i]) && dentro_palabra) {
            /* Continua la palabra */
            palabra[len_palabra++] = original[i];
        } else if (es_separador(original[i]) && dentro_palabra) {
            /* Fin de la palabra, verificar si es reservada */
            palabra[len_palabra] = '\0';

            char *traduccion = buscar_traduccion(palabra);

            if (traduccion != NULL) {
                /* Es palabra reservada, escribir traduccion */
                for (k = 0; traduccion[k] != '\0'; k++) {
                    traducido[j++] = traduccion[k];
                }
                printf("  Traducido: %-15s -> %s\n", palabra, traduccion);
            } else {
                /* No es reservada, escribir la palabra original */
                for (k = 0; k < len_palabra; k++) {
                    traducido[j++] = palabra[k];
                }
            }

            /* Escribir el separador */
            traducido[j++] = original[i];
            dentro_palabra = 0;
        } else {
            /* Es separador fuera de palabra, copiar tal cual */
            traducido[j++] = original[i];
        }
        i++;
    }

    /* Si quedo una palabra al final del archivo */
    if (dentro_palabra) {
        palabra[len_palabra] = '\0';
        char *traduccion = buscar_traduccion(palabra);
        if (traduccion != NULL) {
            for (k = 0; traduccion[k] != '\0'; k++) {
                traducido[j++] = traduccion[k];
            }
            printf("  Traducido: %-15s -> %s\n", palabra, traduccion);
        } else {
            for (k = 0; k < len_palabra; k++) {
                traducido[j++] = palabra[k];
            }
        }
    }

    traducido[j] = '\0';
    return traducido;
}

/*
 * Guarda el texto traducido en un archivo de salida.
 */
void guardar_traduccion(const char *nombre_salida, const char *contenido) {
    FILE *archivo;

    archivo = fopen(nombre_salida, "w");
    if (archivo == NULL) {
        fprintf(stderr, "  [ERROR] No se pudo crear el archivo de salida '%s'.\n", nombre_salida);
        return;
    }

    fprintf(archivo, "%s", contenido);
    fclose(archivo);

    printf("  [OK] Traduccion guardada en '%s'.\n", nombre_salida);
}

/*
 * Libera la memoria dinamica del archivo cargado.
 */
void liberar_archivo(ArchivoC *ac) {
    if (ac != NULL) {
        free(ac->contenido);
        free(ac);
    }
}

/*
 * Crea un archivo C de prueba para demostrar el funcionamiento.
 */
void crear_archivo_prueba(const char *nombre) {
    FILE *archivo;
    archivo = fopen(nombre, "w");
    if (archivo == NULL) {
        fprintf(stderr, "  [ERROR] No se pudo crear archivo de prueba.\n");
        return;
    }

    fprintf(archivo, "#include <stdio.h>\n\n");
    fprintf(archivo, "int main() {\n");
    fprintf(archivo, "    int x = 10;\n");
    fprintf(archivo, "    float y = 3.14;\n");
    fprintf(archivo, "    char letra = 'A';\n\n");
    fprintf(archivo, "    if (x > 0) {\n");
    fprintf(archivo, "        while (x > 0) {\n");
    fprintf(archivo, "            x--;\n");
    fprintf(archivo, "        }\n");
    fprintf(archivo, "    } else {\n");
    fprintf(archivo, "        return 0;\n");
    fprintf(archivo, "    }\n\n");
    fprintf(archivo, "    for (int i = 0; i < 5; i++) {\n");
    fprintf(archivo, "        printf(\"Hola\");\n");
    fprintf(archivo, "    }\n\n");
    fprintf(archivo, "    return 0;\n");
    fprintf(archivo, "}\n");

    fclose(archivo);
    printf("  [OK] Archivo de prueba '%s' creado.\n", nombre);
}

/*
 * Funcion principal.
 */
int main() {
    ArchivoC *archivo_cargado;
    char *texto_traducido;
    char nombre_archivo[200];
    char nombre_salida[200];
    int opcion;

    /* Inicializa el diccionario de palabras reservadas */
    inicializar_diccionario();

    printf("==================================================\n");
    printf("  TRADUCTOR DE PALABRAS RESERVADAS C -> ESPANOL\n");
    printf("  Memoria dinamica para carga de archivos\n");
    printf("==================================================\n\n");

    printf("  Opciones:\n");
    printf("    1. Traducir archivo C existente\n");
    printf("    2. Crear archivo de prueba y traducirlo\n");
    printf("    3. Salir\n\n");
    printf("  Seleccione una opcion (1-3): ");
    scanf("%d", &opcion);
    getchar();  /* Limpiar buffer */

    if (opcion == 1) {
        printf("\n  Ingrese el nombre del archivo C a traducir: ");
        fgets(nombre_archivo, sizeof(nombre_archivo), stdin);
        nombre_archivo[strcspn(nombre_archivo, "\n")] = '\0';  /* Quitar salto de linea */

        printf("\n  Ingrese el nombre del archivo de salida: ");
        fgets(nombre_salida, sizeof(nombre_salida), stdin);
        nombre_salida[strcspn(nombre_salida, "\n")] = '\0';

    } else if (opcion == 2) {
        /* Crear archivo de prueba */
        crear_archivo_prueba("prueba.c");
        strcpy(nombre_archivo, "prueba.c");
        strcpy(nombre_salida, "prueba_traducida.c");
        printf("\n");

    } else {
        printf("\n  Saliendo...\n");
        return 0;
    }

    printf("\n  ");
    printf("========================================\n\n");

    /* CARGAR ARCHIVO EN MEMORIA DINAMICA (lo que pide el enunciado) */
    printf("  [1] Cargando archivo en memoria dinamica...\n");
    archivo_cargado = cargar_archivo(nombre_archivo);

    if (archivo_cargado == NULL) {
        printf("\n  Presione Enter para salir...");
        getchar();
        return EXIT_FAILURE;
    }

    /* Mostrar contenido original */
    printf("\n  [2] Contenido original cargado en memoria:\n");
    printf("  ----------------------------------------\n");
    printf("%s", archivo_cargado->contenido);
    printf("  ----------------------------------------\n");

    /* Traducir palabras reservadas */
    printf("\n  [3] Traduciendo palabras reservadas...\n");
    texto_traducido = traducir_contenido(archivo_cargado->contenido, archivo_cargado->tamano);

    if (texto_traducido == NULL) {
        liberar_archivo(archivo_cargado);
        printf("\n  Presione Enter para salir...");
        getchar();
        return EXIT_FAILURE;
    }

    /* Mostrar contenido traducido */
    printf("\n  [4] Contenido traducido:\n");
    printf("  ----------------------------------------\n");
    printf("%s", texto_traducido);
    printf("  ----------------------------------------\n");

    /* Guardar en archivo */
    printf("\n  [5] Guardando traduccion...\n");
    guardar_traduccion(nombre_salida, texto_traducido);

    /* Liberar memoria dinamica */
    free(texto_traducido);
    liberar_archivo(archivo_cargado);

    printf("\n  [6] Memoria dinamica liberada.\n");
    printf("\n  *** PROCESO COMPLETO ***\n");
    printf("\n  Presione Enter para salir...");
    getchar();

    return EXIT_SUCCESS;
}
