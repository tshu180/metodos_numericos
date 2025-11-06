#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Leer matriz desde archivo
int leer_matriz(char *nombre, int *n, double ***A, double **b) {
	FILE *file = fopen(nombre, "r");
	if (!file) return -1;
	
	fscanf(file, "%d", n);
	
	*A = (double **)malloc(*n * sizeof(double *));
	for (int i = 0; i < *n; i++){
		(*A)[i] = (double *)malloc(*n * sizeof(double));
	}
	
	*b = (double *)malloc(*n * sizeof(double));
	
	for (int i = 0; i < *n; i++) {
		for (int j = 0; j < *n; j++)
			fscanf(file, "%lf", &(*A)[i][j]);
		fscanf(file, "%lf", &(*b)[i]);
	}
	
	fclose(file);
	return 0;
}

int jacobi(int n, double **A, double *b, double *x) {
	double *x_old = (double *)malloc(n * sizeof(double));
	double tol = 1e-4, error;
	int max_iter = 10000;
	
	
	for (int i = 0; i < n; i++)
		x[i] = x_old[i] = 0.0;
	
	for (int iter = 0; iter < max_iter; iter++) {
		for (int i = 0; i < n; i++) {
			double suma = 0.0;
			for (int j = 0; j < n; j++) {
				if (j != i)
					suma += A[i][j] * x_old[j];
			}
			if (fabs(A[i][i]) < 1e-12) {
				printf("Division por cero en fila %d\n", i);
				free(x_old);
				return -1;
			}
			x[i] = (b[i] - suma) / A[i][i];
		}
		
		// Calcular error
		error = 0.0;
		for (int i = 0; i < n; i++){
			double suma=0.0;
			for(int j=0;  j < n; j++){
				suma+=A[i][j]*x[j];
			}
			double ri=suma-b[i]; //residuo de la ecuacion i
			error+=ri*ri;
		}
		error = sqrt(error);
		/*Mayor precision en la solucion final 
		Evita falsas convergencias*/
		
		if (error < tol) {
			printf("error= %lf\ntolerancia= %lf\n",error, tol);
			printf("Cantidad de iteraciones: %d\n", iter);
			free(x_old);
			return 0; // Convergencia
		}
		
		// Actualizar x_old
		for (int i = 0; i < n; i++)
			x_old[i] = x[i];
	}
	
	free(x_old);
	
	printf("error=%lf\ntolerancia: %lf\n",error, tol);
	printf("No converge en %d iteraciones\n", max_iter);
	return -1;
}

void print_solution(double *x, int n) {
	printf("Solución:\n");
	for (int i = 0; i < n; i++)
		printf("x[%d] = %lf\n", i, x[i]);
}

int main() {
	int n;
	double **A, *b;
	char nombre[100] = "testo.txt";
	
	if (leer_matriz(nombre, &n, &A, &b) != 0) {
		printf("Error al leer el archivo\n");
		return 1;
	}
	
	double *x = (double *)malloc(n * sizeof(double));
	
	if (jacobi(n, A, b, x) != 0)
		printf("No se pudo resolver el sistema.\n");
	else
		print_solution(x, n);
	
	for (int i = 0; i < n; i++)
		free(A[i]);
	free(A);
	free(b);
	free(x);
	
	return 0;
}
