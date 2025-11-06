#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Función ejemplo: y = f(x)
double f(double x, double a, double b, double c) {
	return a*h*h+b*h+c;
//ah2+bh+c
}

// Función para leer datos desde archivo
int leer_datos(char *nombre, int *n, double **x, double **y, double **c) {
    FILE *file = fopen(nombre, "r");
    if (!file) return -1;

    fscanf(file, "%d", n);
    *x = (double *)malloc(*n * sizeof(double));
    *y = (double *)malloc(*n * sizeof(double));

    if (!*x || !*y) {
        printf("Error: no se pudo asignar memoria\n");
        if (*x) free(*x);
        if (*y) free(*y);
        fclose(file);
        return -2;
    }

    for (int i = 0; i < *n; i++) {
        if (fscanf(file, "%lf %lf", &(*x)[i], &(*y)[i]) != 2) {
            printf("Error: formato de datos incorrecto en la linea %d\n", i+1);
            free(*x);
            free(*y);
            fclose(file);
            return -3;
        }
    }

    fclose(file);
    return 0;
}

// Función de regresión lineal (mínimos cuadrados)
void regresion_lineal(int n, double *x, double *y, double *a, double *b, double *c) {
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;

    for (int i = 0; i < n; i++) {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i]*y[i];
        sum_x2 += x[i]*x[i];
    }

    double denom = n*sum_x2 - sum_x*sum_x;
    if (denom == 0) {
        printf("Error: denominador cero\n");
        *a = *b = 0;
        return;
    }

    *a = (n*sum_xy - sum_x*sum_y) / denom;
    *b = (sum_y*sum_x2 - sum_x*sum_xy) / denom;
}

// Calcular el Error Cuadrático Medio (ECM)
double calcular_ecm(int n, double *x, double *y, double a, double b, double c) {
    double suma = 0;
    for (int i = 0; i < n; i++) {
        double pred = a * x[i] + b;
        suma += (pred - y[i]) * (pred - y[i]);
    }
    return sqrt(suma / n);
}

// Calcular el coeficiente de correlación R (forma alternativa)
double calcular_r(int n, double *x, double *y, double a, double b, double c) {
    double media_y = 0;
    for (int i = 0; i < n; i++) {
        media_y += y[i];
    }
    media_y /= n;

    double sst = 0, sse = 0;
    for (int i = 0; i < n; i++) {
        double pred = a * x[i] + b;
        sst += (y[i] - media_y) * (y[i] - media_y);
        sse += (pred - y[i]) * (pred - y[i]);
    }

    if (sst == 0) return 0;
    return (sst - sse) / sst;
}

void imprimir_resultados(double a, double b, double ecm, double r) {
    printf("Recta de regresion: y = %.6fx + %.6f\n", a, b);
    printf("Error Cuadratico Medio (ECM): %.6f\n", ecm);
    printf("Coeficiente de correlacion R: %.6f\n", r);
}

int main() {
    int n;
    double *x, *y;

    // Leer datos desde archivo
    if (leer_datos("hola.txt", &n, &x, &y) != 0) {
        printf("Error al leer datos\n");
        return -1;
    }

    double a, b, c;
    regresion_lineal(n, x, y, &a, &b, &c);
    imprimir_resultados(a, b, c calcular_ecm(n, x, y, a, b, c), calcular_r(n, x, y, a, b, c));

    free(x);
    free(y);
    return 0;
}
