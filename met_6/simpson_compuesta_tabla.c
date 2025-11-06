#include <stdio.h>
#include <stdlib.h>

/*-------------------------------------------------------
    Función: contar_lineas
    Descripción: Cuenta cuántas líneas (pares x,y) hay
                 en el archivo de datos.
-------------------------------------------------------*/
int contar_lineas(FILE *archivo) {
    int count = 0;
    double x, y;
    while (fscanf(archivo, "%lf %lf", &x, &y) == 2) {
        count++;
    }
    rewind(archivo); // Volver al inicio del archivo
    return count;
}

/*-------------------------------------------------------
    Función: spline_lineal
    Descripción: Calcula el valor interpolado en xi usando
                 interpolación lineal entre los puntos (x, y).
-------------------------------------------------------*/
double spline_lineal(double *x, double *y, int n, double xi) {
    for (int i = 0; i < n - 1; i++) {
        if (xi >= x[i] && xi <= x[i + 1]) {
            double m = (y[i + 1] - y[i]) / (x[i + 1] - x[i]);
            return y[i] + m * (xi - x[i]);
        }
    }
    return 0.0; // En caso de estar fuera del rango
}

/*-------------------------------------------------------
    Función: construir_tabla_equiespaciada
    Descripción: Genera una tabla equiespaciada (xe, ye)
                 a partir de los datos (x, y) usando spline lineal.
-------------------------------------------------------*/
void construir_tabla_equiespaciada(double *x, double *y, int m,
                                   double a, double b, int n,
                                   double *xe, double *ye) {
    double h = (b - a) / n;
    for (int i = 0; i <= n; i++) {
        xe[i] = a + i * h;                      // Calcula xi
        ye[i] = spline_lineal(x, y, m, xe[i]); // Interpola yi
    }
}

/*-------------------------------------------------------
    Función: simpson_compuesto
    Descripción: Calcula la integral por el método de Simpson 1/3
                 compuesto, dados los puntos (x, y) equiespaciados.
-------------------------------------------------------*/
double simpson_compuesto(double *y, int n, double h) {
    double suma = y[0] + y[n];  // extremos
    for (int i = 1; i < n; i++) {
        if (i % 2 == 0)
            suma += 2 * y[i];   // coeficiente 2 para pares
        else
            suma += 4 * y[i];   // coeficiente 4 para impares
    }
    return (h / 3.0) * suma;
}

/*-------------------------------------------------------
    Función: leer_datos
    Descripción: Lee los pares (x, y) desde un archivo .txt
                 y los guarda en arreglos dinámicos.
-------------------------------------------------------*/
void leer_datos(const char *nombre_archivo, double **x, double **y, int *m) {
    FILE *archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombre_archivo);
        exit(1);
    }

    // Contar cantidad de líneas válidas
    *m = contar_lineas(archivo);

    // Reservar memoria
    *x = (double *)malloc((*m) * sizeof(double));
    *y = (double *)malloc((*m) * sizeof(double));

    // Leer datos
    for (int i = 0; i < *m; i++) {
        fscanf(archivo, "%lf %lf", &((*x)[i]), &((*y)[i]));
    }

    fclose(archivo);
}

/*-------------------------------------------------------
    Función principal
-------------------------------------------------------*/
int main() {
    int m, n;
    double a, b;
    double *x, *y;

    printf("=== Integracion numerica (Simpson 1/3) ===\n\n");

    // Leer datos desde el archivo
    leer_datos("texto.txt", &x, &y, &m);
    printf("Se leyeron %d puntos desde 'datos.txt'\n", m);

    // Determinar límites del intervalo
    a = x[0];
    b = x[m - 1];

    // Ajustar n según si m es par o impar
    if (m % 2 == 0)
        n = m;
    else
        n = m + 1;

    double h = (b - a) / n;

    // Reservar memoria para tabla equiespaciada
    double *xe = (double *)malloc((n + 1) * sizeof(double));
    double *ye = (double *)malloc((n + 1) * sizeof(double));

    // Construir tabla equiespaciada
    construir_tabla_equiespaciada(x, y, m, a, b, n, xe, ye);

    // Calcular integral con Simpson
    double I = simpson_compuesto(ye, n, h);

    // Mostrar resultado
    printf("\n=== Resultado ===\n");
    printf("Integral aproximada: %.6lf\n", I);

    // Liberar memoria
    free(x);
    free(y);
    free(xe);
    free(ye);

    return 0;
}
