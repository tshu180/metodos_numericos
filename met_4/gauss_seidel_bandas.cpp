#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//funcion para crear y llenar la matriz A y vector b
void crear_sistema(int n, double ***A, double **b){
	*A = (double **)malloc(n * sizeof(double *));
	*b = (double *)malloc(n * sizeof(double));
	
	for (int i = 0; i < n; i++) {
		(*A)[i] = (double *)calloc(n, sizeof(double));
		(*b)[i] = 5.0;
	}
	
	for (int i = 0; i < n; i++) {
		(*A)[i][i] = 12.0;       // diagonal principal
		if (i > 0) (*A)[i][i-1] = -2.0;
		if (i < n-1) (*A)[i][i+1] = -2.0;
		if (i > 1) (*A)[i][i-2] = 1.0;
		if (i < n-2) (*A)[i][i+2] = 1.0;
	}
}
double calcular_residuo(int n, double **A, double *b, double *x) {
	double residuo = 0.0;
	for (int i = 0; i < n; i++) {
		double suma = 0.0;
		for (int j = 0; j < n; j++) suma += A[i][j] * x[j];
		residuo += (suma - b[i]) * (suma - b[i]);
	}
	return sqrt(residuo);
}
	

int gauss_seidel(int n, double **A, double *b, double *x, int bw) {
	double *x_old = (double *)malloc(n * sizeof(double));
	double tol = 1e-12, error;
	int max_iter = 10000, iter = 0;
	
	// Inicializar x en cero
	for (int i = 0; i < n; i++) {
		x[i] = 0.0;
		x_old[i] = 0.0;
	}
	
	do {
		iter++;
		for (int i = 0; i < n; i++) {
			double suma = 0.0;   // <-- reiniciar suma en cada fila
			
			int jmin = (i - bw > 0) ? i - bw : 0;
			int jmax = (i + bw < n) ? i + bw : n - 1;
				
			for (int j = jmin; j <= jmax; j++) {
				if(j<i){
					suma += A[i][j] * x[j];
				}
				
				else if(j > i){
					suma += A[i][j] * x_old[j];
				}				
			}
			
			x[i] = (b[i] - suma) / A[i][i];
		}
		
		// calcular error
		error = 0.0;
		for (int i = 0; i < n; i++) {
			error += (x[i] - x_old[i]) * (x[i] - x_old[i]);
		}
		error = sqrt(error);
		
		//Calcular residuo
		double residuo=calcular_residuo(n,A,b,x);
		
		// Mostrar iteración, error y residuo
		printf("Iter %3d: Error = %.2e, Residuo = %.2e\n", iter, error, residuo);
		
		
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

int calcular_ancho_banda(int n, double **A){
	/*medida que indica cuántas diagonales alrededor
	de la principal tienen elementos !=0*/
	int bw=0;
	/*BW(A)=max{|j-i|:A(i,j)?=0}*/
	for(int i = 0; i < n; i++){
		for(int j = 0; j < n; j++){
			if(fabs(A[i][j])> 1e-14){
				int dif=abs(j-i);
				if(dif>bw){
					bw=dif;
				}
			}
		}
	}
	return bw;
}

int main() {
	int n=50; //tamaño del sistema
	double **A, *b;
	crear_sistema(n, &A, &b); //crea matriz banda y vector b
	
	double *x = (double *)malloc(n * sizeof(double));
	
	int bw = calcular_ancho_banda(n, A); //funcion calcular_ancho_banda
	printf("Ancho de banda = %d\n", bw);

	if (gauss_seidel(n, A, b, x,bw) != 0)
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
