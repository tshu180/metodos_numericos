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

int gauss_seidel_sor(int n, double **A, double *b, double *x, double omega) {
	double *x_old = (double *)malloc(n * sizeof(double));
	double tol = 1e-10, error;
	int max_iter = 20000, iter = 0;
	
	// Inicializar x en cero
	for (int i = 0; i < n; i++) {
		x[i] = 0.0;
		x_old[i] = 0.0;
	}
	
	do {
		for (int i = 0; i < n; i++) {
			double suma = 0.0;   // <-- reiniciar suma en cada fila
			
			// parte izquierda (valores ya actualizados)
			for (int j = 0; j < i; j++) {
				suma += A[i][j] * x[j];
			}

			
			// parte derecha (valores viejos)
			for (int j = i + 1; j < n; j++) {
				suma += A[i][j] * x_old[j];
			}
			double x_gs = (b[i] - suma) / A[i][i];
			x[i]=(1-omega)*x_old[i]+omega*x_gs;

			iter++;
		}
		
		// calcular errors
		error = 0.0;
		for (int i = 0; i < n; i++) {
			error += (x[i] - x_old[i]) * (x[i] - x_old[i]);
		}
		error = sqrt(error);
		
		// copiar x a x_old
		for (int i = 0; i < n; i++) {
			x_old[i] = x[i];
		}
		
	} while (error > tol && iter < max_iter);
	
	free(x_old);
	
	if (error < tol){
		printf("Convergió en %d iteraciones\n",iter);
		return 0; // Convergió
	}
		
	else {
		printf("No converge en %d iteraciones\n", max_iter);
		return -1;
	}
}



void print_solution(double *x, int n) {
	printf("Solución:\n");
	for (int i = 0; i < n; i++)
		printf("x[%d] = %lf\n", i, x[i]);
}

int main() {
	int n;
	double **A, *b, omega=0.5; 
	//en omega el valor siempre lo ponen implicito, esto se cambia, no es cero
	char nombre[100] = "testo.txt";
	
	if (leer_matriz(nombre, &n, &A, &b) != 0) {
		printf("Error al leer el archivo\n");
		return 1;
	}
	
	double *x = (double *)malloc(n * sizeof(double));
	
	if (gauss_seidel_sor(n, A, b, x, omega) != 0)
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
