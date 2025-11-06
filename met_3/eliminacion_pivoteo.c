#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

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

// Eliminación Gaussiana
int eliminacion_gaussiana(int n, double **A, double *b, double *x, double *det) {
	int i, j, k, p;
	double aux;
	*det=1.0;
	
	// Eliminación hacia adelante
	for (i = 0; i < n-1; i++) {
		//pivoteo parcial
		p=i; 
		if(fabs(A[i][i])<1e-12){
			for(int l=i+1; l<n; l++){
				if(fabs(A[l][i])>fabs(A[p][i])){
					p=l;
				}
			}
			if(p!=i){ 
				for(int m=i; m<n; m++){
					aux=A[p][m];
					A[p][m]=A[i][m];
					A[i][m]=aux;
				}
				aux=b[p];
				b[p]=b[i];
				b[i]=aux;
				
				*det *= -1.0; // cambio de signo al intercambiar filas
			}
		}
		
		
		for (j = i+1; j < n; j++) {
			double factor = A[j][i] / A[i][i];
			for (k = i; k < n; k++){
				A[j][k] -= factor * A[i][k];
				
			}
			b[j] -= factor * b[i];
		}
	}
	
	// Verificar si la matriz es singular
	for (i = 0; i < n; i++){
		if (fabs(A[i][i]) < 1e-12) return -1;
		*det *=A[i][i]; //producto de la diagonal
	}
	
	
	
	// Sustitución regresiva
	for (i = n-1; i >= 0; i--) {
		double suma = b[i];
		for (j = i+1; j < n; j++){
			suma -= A[i][j] * x[j];
		}
		
		x[i] = suma / A[i][i];
	}
	
	return 0;
}

// Función para imprimir solución
void print_solution(double *x, int n, double *det) {
	printf("Solución:\n");
	for (int i = 0; i < n; i++){
		printf("x[%d] = %lf\n", i, x[i]);
	}
	printf("Determinante = %lf\n", *det);
	

}

int main() {
	int n;
	double det;
	double **A, *b; //matriz de coeficientes y vector de términos independientes
	char nombre[100]={"testo.txt"}; 
	//debe estar en el desktop sino no lo encuentra
	
	if (leer_matriz(nombre, &n, &A, &b) != 0) {
		printf("Error al leer la matriz\n");
		return 1;
	}
	
	double *x = (double *)malloc(n * sizeof(double)); // Vector solución
	
	if (eliminacion_gaussiana(n, A, b, x, &det) != 0) {
		printf("La matriz es singular, no tiene solución única.\n");
	} else {
		print_solution(x, n, &det);
	}
	
	// Liberar memoria
	for (int i = 0; i < n; i++) free(A[i]);
	free(A);
	free(b);
	free(x);
	
	return 0;
}


