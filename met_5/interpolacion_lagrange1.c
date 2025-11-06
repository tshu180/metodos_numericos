/*
 * interpolacion_lagrange.c
 *
 * Este programa realiza la interpolación de Lagrange para un conjunto de puntos dados.
 * 
 * Funciones principales:
 * - leer_datos: Lee los datos (número de puntos, valores x e y) desde un archivo de texto.
 * - interpolacion_lagrange: Calcula el valor interpolado en un punto xi usando el método de Lagrange.
 * - main: Orquesta la lectura de datos, realiza la interpolación y muestra el resultado.
 *
 * Modificaciones:
 * - Para cambiar el archivo de entrada, modifique el nombre en la llamada a leer_datos en main.
 * - Para interpolar en otro punto, cambie el valor de xi en main.
 *
 * Uso:
 * 1. Prepare un archivo de texto con el siguiente formato:
 *      n
 *      x0 y0
 *      x1 y1
 *      ...
 *      xn yn
 *    donde n es el número de puntos, y cada línea siguiente contiene los valores x e y.
 * 2. Compile y ejecute el programa.
 * 3. El resultado interpolado se mostrará en consola.
 *
 * Nota:
 * - El programa utiliza memoria dinámica para almacenar los puntos. Recuerde liberar la memoria al final.
 * - Si ocurre un error al leer el archivo, se mostrará un mensaje y el programa terminará.
 */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

//funcion a insertar
double f(double x) {
	return 4*pow(x,3)-3*pow(x,2)+2;
}

double calcular_error(double xi, double yi){
	double valor_real = f(xi);
	return fabs(valor_real - yi);   // |f(x) - P(x)|
}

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

double interpolacion_lagrange(double *x, double *y, int n, double xi){
	double suma = 0.0;
	for(int i = 0; i < n; i++){
		double termino = 1.0;
		for(int j = 0; j < n; j++){
			if(j != i){
				termino *= (xi - x[j]) / (x[i] - x[j]);
			}
		}
		suma += y[i] * termino; 
	}
	return suma;
}

void mostrar_resultado(double xi, double yi){
    printf("El valor interpolado en x = %.2f es y = %.6f\n", xi, yi);
	double error = calcular_error(xi, yi);
	printf("Error absoluto en x = %.2f: %.6f\n", xi, error);
}

int main(){
    int n;
    double *x, *y;
    if(leer_datos("lagrange.txt", &n, &x, &y) != 0){
        printf("Error al leer los datos\n");
        return -1;
    }

    double xi = 2.5; // Punto donde se desea interpolar
    double yi = interpolacion_lagrange(x, y, n, xi);
    mostrar_resultado(xi, yi);

    free(x);
    free(y);
    return 0;
}
