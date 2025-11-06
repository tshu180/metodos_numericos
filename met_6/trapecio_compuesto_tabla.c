#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

/*----------------------------------------------------------
   FUNCION: leer_datos
-----------------------------------------------------------*/
int leer_datos(const char *nombre_archivo, double x[], double y[]) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombre_archivo);
        return -1;
    }

    int n = 0;
    while (fscanf(archivo, "%lf %lf", &x[n], &y[n]) == 2) {
        n++;
    }

    fclose(archivo);
    return n;
}

/*----------------------------------------------------------
   FUNCION: spline_cubico
   Calcula las segundas derivadas (M[i]) del spline cúbico.
-----------------------------------------------------------*/
void spline_cubico(double x[], double y[], int n, double M[]) {
    double h[MAX], alfa[MAX], l[MAX], mu[MAX], z[MAX];
    int i;

    for (i = 0; i < n - 1; i++) {
        h[i] = x[i + 1] - x[i];
    }

    for (i = 1; i < n - 1; i++) {
        alfa[i] = (3.0 / h[i]) * (y[i + 1] - y[i]) - (3.0 / h[i - 1]) * (y[i] - y[i - 1]);
    }

    l[0] = 1.0;
    mu[0] = 0.0;
    z[0] = 0.0;

    for (i = 1; i < n - 1; i++) {
        l[i] = 2.0 * (x[i + 1] - x[i - 1]) - h[i - 1] * mu[i - 1];
        mu[i] = h[i] / l[i];
        z[i] = (alfa[i] - h[i - 1] * z[i - 1]) / l[i];
    }

    l[n - 1] = 1.0;
    z[n - 1] = 0.0;
    M[n - 1] = 0.0;

    for (i = n - 2; i >= 0; i--) {
        M[i] = z[i] - mu[i] * M[i + 1];
    }
}

/*----------------------------------------------------------
   FUNCION: spline_eval
   Evalúa el spline cúbico en un punto x_eval.
-----------------------------------------------------------*/
double spline_eval(double x[], double y[], double M[], int n, double x_eval) {
    int i;
    for (i = n - 2; i >= 0; i--) {
        if (x_eval >= x[i]) break;
    }

    double h = x[i + 1] - x[i];
    double A = (x[i + 1] - x_eval) / h;
    double B = (x_eval - x[i]) / h;

    double S = A * y[i] + B * y[i + 1]
        + ((A * A * A - A) * M[i] + (B * B * B - B) * M[i + 1]) * (h * h) / 6.0;

    return S;
}

/*----------------------------------------------------------
   FUNCION: trapecio_tabla
   Aplica la regla del trapecio con puntos equiespaciados.
-----------------------------------------------------------*/
double trapecio_tabla(double x[], double y[], int n) {
    double h = (x[n - 1] - x[0]) / (n - 1);
    double suma = y[0] + y[n - 1];
    for (int i = 1; i < n - 1; i++) {
        suma += 2 * y[i];
    }
    return (h / 2.0) * suma;
}

/*----------------------------------------------------------
   FUNCION PRINCIPAL
-----------------------------------------------------------*/
int main() {
    double x[MAX], y[MAX], M[MAX];
    int n;

    printf("=== Metodo del Trapecio con Spline Cubico ===\n");

    n = leer_datos("texto.txt", x, y);
    if (n < 3) {
        printf("Error: se necesitan al menos 3 puntos.\n");
        return 1;
    }

    spline_cubico(x, y, n, M);

    // Generar puntos equiespaciados
    int m = 20; // cantidad de puntos equiespaciados
    double x_eq[MAX], y_eq[MAX];
    double a = x[0], b = x[n - 1];
    double h_eq = (b - a) / (m - 1);

    for (int i = 0; i < m; i++) {
        x_eq[i] = a + i * h_eq;
        y_eq[i] = spline_eval(x, y, M, n, x_eq[i]);
    }

    double I = trapecio_tabla(x_eq, y_eq, m);

    printf("\nIntegral aproximada con spline cubico: %.6lf\n", I);
    return 0;
}
