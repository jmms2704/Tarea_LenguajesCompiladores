#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    double *coef;
    int n;
} Polinomio;

Polinomio *generar_coeficientes(int n) {
    int i, j;
    if (n < 0) {
        fprintf(stderr, "Error: n debe ser no negativo.\n");
        exit(EXIT_FAILURE);
    }
    Polinomio *p = (Polinomio *)malloc(sizeof(Polinomio));
    if (p == NULL) {
        fprintf(stderr, "Error: no se pudo asignar memoria.\n");
        exit(EXIT_FAILURE);
    }
    p->coef = (double *)malloc((n + 1) * sizeof(double));
    if (p->coef == NULL) {
        fprintf(stderr, "Error: no se pudo asignar memoria para coeficientes.\n");
        free(p);
        exit(EXIT_FAILURE);
    }
    p->n = n;
    p->coef[0] = 1.0;
    for (i = 1; i <= n; i++) {
        for (j = i; j >= 1; j--) {
            p->coef[j] = p->coef[j] + p->coef[j - 1];
        }
    }
    return p;
}

void mostrar_polinomio(Polinomio *p) {
    int k, exponente;
    double coef;
    printf("\n");
    printf("  Polinomio generado:\n");
    printf("  (x+1)^%d = ", p->n);
    for (k = 0; k <= p->n; k++) {
        exponente = p->n - k;
        coef = p->coef[k];
        if (k > 0 && coef > 0) printf(" + ");
        if (exponente == 0) {
            printf("%.0f", coef);
        } else if (exponente == 1) {
            if (coef == 1.0) printf("x");
            else printf("%.0fx", coef);
        } else {
            if (coef == 1.0) printf("x^%d", exponente);
            else printf("%.0fx^%d", coef, exponente);
        }
    }
    printf("\n\n");
}

double evaluar_polinomio(Polinomio *p, double x) {
    int k, exponente;
    double resultado = 0.0, potencia, termino;
    
    printf("  Evaluacion paso a paso para x = %.1f:\n", x);
    printf("  +-------+--------------+--------------+--------------+\n");
    printf("  |  %-4s | %-12s | %-12s | %-12s |\n", "k", "Coeficiente", "x^(n-k)", "Termino");
    printf("  +-------+--------------+--------------+--------------+\n");
    
    for (k = 0; k <= p->n; k++) {
        exponente = p->n - k;
        potencia = pow(x, exponente);
        termino = p->coef[k] * potencia;
        printf("  | %-5d | %-12.0f | %-12.0f | %-12.0f |\n", 
               k, p->coef[k], potencia, termino);
        resultado += termino;
    }
    
    printf("  +-------+--------------+--------------+--------------+\n");
    printf("\n");
    printf("  Resultado: (%.1f + 1)^%d = %.0f\n", x, p->n, resultado);
    printf("  Verificacion: %.0f^%d = %.0f\n\n", x + 1, p->n, pow(x + 1, p->n));
    
    return resultado;
}

void liberar_polinomio(Polinomio *p) {
    if (p != NULL) {
        free(p->coef);
        free(p);
    }
}

void benchmark_n100(const char *archivo_salida, const char *lenguaje) {
    int k, exponente;
    double resultado, tiempo, x;
    clock_t inicio, fin;
    Polinomio *p;
    FILE *archivo;
    
    printf("  ===========================================\n");
    printf("  MIDIENDO TIEMPO PARA n=100\n");
    printf("  ===========================================\n\n");
    
    inicio = clock();
    p = generar_coeficientes(100);
    x = 2.0;
    resultado = 0.0;
    for (k = 0; k <= p->n; k++) {
        exponente = p->n - k;
        resultado += p->coef[k] * pow(x, exponente);
    }
    fin = clock();
    tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;
    
    printf("  Tiempo de ejecucion: %.6f segundos\n", tiempo);
    printf("  (2+1)^100 = 3^100 = numero de 48 digitos\n\n");
    
    archivo = fopen(archivo_salida, "a");
    if (archivo != NULL) {
        fprintf(archivo, "Lenguaje %s: %.6f segundos (n=100)\n", lenguaje, tiempo);
        fclose(archivo);
    }
    liberar_polinomio(p);
}

int main() {
    int n;
    double x;
    Polinomio *p;
    FILE *archivo;
    
    printf("==============================================\n");
    printf("    GENERADOR DE POLINOMIOS (x+1)^n          \n");
    printf("    Triangulo de Pascal - Lenguaje C         \n");
    printf("==============================================\n\n");
    
    printf("  Ingrese el valor de n (entero no negativo): ");
    scanf("%d", &n);
    if (n < 0) {
        fprintf(stderr, "  Error: n debe ser no negativo.\n");
        return EXIT_FAILURE;
    }
    printf("  Ingrese el valor de x: ");
    scanf("%lf", &x);
    
    p = generar_coeficientes(n);
    mostrar_polinomio(p);
    evaluar_polinomio(p, x);
    liberar_polinomio(p);
    
    archivo = fopen("../resultados.txt", "w");
    if (archivo != NULL) {
        fprintf(archivo, "Resultados de tiempo - Problema 1\n");
        fprintf(archivo, "====================================\n");
        fclose(archivo);
    }
    
    benchmark_n100("../resultados.txt", "C");
    
    printf("  Resultados guardados en 'resultados.txt'.\n");
    printf("\n  Presione Enter para salir...");
    getchar();
    getchar();
    return EXIT_SUCCESS;
}
