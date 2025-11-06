#include <stdio.h>
#include <stdlib.h>

// Lee los datos del archivo
int leer_datos(char *nombre, int *n, double **x, double **y) {
    FILE *file = fopen(nombre, "r");
    if (!file) return -1;

    fscanf(file, "%d", n);

    *x = (double *)malloc(*n * sizeof(double));
    *y = (double *)malloc(*n * sizeof(double));

    for (int i = 0; i < *n; i++) {
        fscanf(file, "%lf %lf", &(*x)[i], &(*y)[i]);
    }

    fclose(file);
    return 0;
}

// Calcula el valor interpolado en xi usando Lagrange
double lagrange(double *x, double *y, int n, double xi) {
    double resultado = 0.0;

    // Imprime el polinomio de Lagrange en formato más claro
    printf("Polinomio de Lagrange:\nL(x) =\n");
    for (int i = 0; i < n; i++) {
        printf("  %.6f", y[i]);
        for (int j = 0; j < n; j++) {
            if (j != i) {
                printf(" * (x - %.6f)/(%.6f - %.6f)", x[j], x[i], x[j]);
            }
        }
        if (i < n - 1) printf("\n+");
    }
    printf("\n");

    // Calcula el valor interpolado en xi
    for (int i = 0; i < n; i++) {
        double termino = y[i];
        for (int j = 0; j < n; j++) {
            if (j != i) {
                termino *= (xi - x[j]) / (x[i] - x[j]);
            }
        }
        resultado += termino;
    }
    return resultado;
}

int main() {
    int n;
    double *x, *y;
    if (leer_datos("hola.txt", &n, &x, &y) != 0) {
        printf("Error al leer los datos\n");
        return -1;
    }

    double xi;
    printf("Ingrese el valor de x para interpolar: ");
    scanf("%lf", &xi);

    double yi = lagrange(x, y, n, xi);
    printf("El valor interpolado en x = %.6f es y = %.6f\n", xi, yi);

    free(x);
    free(y);
    return 0;
}
