#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*----------------------------------------------------------
FUNCION: f(x)
Define la función matemática que se desea derivar.
En este ejemplo: f(x) = sin(x)
----------------------------------------------------------*/
double f(double x) {
	return sin(x); // Ejemplo: función a derivar
}

/*----------------------------------------------------------
FUNCION: diferenciacion_numerica
Calcula la derivada aproximada de f(x) en el intervalo [a, b]
usando el método de diferencias finitas:
- Hacia adelante en el primer punto
- Centrada en los puntos intermedios
- Hacia atrás en el último punto

Parámetros:
a -> límite inferior del intervalo
b -> límite superior del intervalo
n -> número de subintervalos (cantidad de puntos - 1)
----------------------------------------------------------*/
double diferenciacion_numerica(double a, double b, int n) {
	double h = (b - a) / n; // tamaño del paso o incremento en x
	
	// Se crean arreglos dinámicos para almacenar los valores de x y f'(x)
	double *fp = (double*)malloc((n + 1) * sizeof(double));
	double *x = (double*)malloc((n + 1) * sizeof(double));
	
	// Verificación de memoria
	if (fp == NULL || x == NULL) {
		printf("Error de memoria.\n");
		return 0.0;
	}
	
	// Se abre un archivo de texto donde se guardarán los resultados
	FILE *archivo = fopen("resultados.txt", "w");
	if (archivo == NULL) {
		printf("No se pudo crear el archivo.\n");
		free(fp);
		free(x);
		return 0.0;
	}
	
	/*----------------------------------------------------------
	Cálculo de derivadas según el tipo de punto:
	- Primer punto (x[0]): diferencia hacia adelante
	- Último punto (x[n]): diferencia hacia atrás
	- Puntos intermedios: diferencia centrada
	----------------------------------------------------------*/
	
	// Diferencia hacia atrás en el último punto
	fp[n] = (f(b) - f(b - h)) / h;
	
	// Diferencia hacia adelante en el primer punto
	fp[0] = (f(a + h) - f(a)) / h;
	
	// Asignamos los valores extremos del intervalo
	x[0] = a;
	x[n] = b;
	
	// Escribimos un encabezado en el archivo
	fprintf(archivo, "x\tf'(x)\n");
	
	// Guardamos el primer punto (derivada hacia adelante)
	fprintf(archivo, "%lf\t%lf\n", x[0], fp[0]);
	
	// Bucle para los puntos intermedios: usa la fórmula centrada
	for (int i = 1; i < n; i++) {
		x[i] = a + i * h;
		fp[i] = (f(x[i] + h) - f(x[i] - h)) / (2 * h); // Diferencia centrada
		fprintf(archivo, "%lf\t%lf\n", x[i], fp[i]);   // Se guarda en el archivo
	}
	
	// Guardamos el último punto (diferencia hacia atrás)
	fprintf(archivo, "%lf\t%lf\n", x[n], fp[n]);
	
	// Cerramos el archivo
	fclose(archivo);
	
	// Liberamos la memoria reservada
	free(fp);
	free(x);
	
	// Mensaje final en consola
	printf("Los resultados se guardaron en 'resultados.txt'\n");
	
	return 0.0;
}

/*----------------------------------------------------------
FUNCION PRINCIPAL: main()
Pide los valores de entrada al usuario (a, b, n)
y llama a la función de diferenciación.
----------------------------------------------------------*/
int main() {
	double a, b;
	int n;
	
	printf("Ingrese el limite inferior a: ");
	scanf("%lf", &a);
	printf("Ingrese el limite superior b: ");
	scanf("%lf", &b);
	printf("Ingrese el numero de subintervalos n: ");
	scanf("%d", &n);
	
	// Llamada a la función principal de cálculo
	diferenciacion_numerica(a, b, n);
	
	return 0;
}
