#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Función para leer datos desde archivo
int leerDatos(const char *filename, double **x, double **y, int *n, int *grado) {
	FILE *fp = fopen(filename, "r");
	if (!fp) {
		printf("Error abriendo archivo.\n");
		return 0;
	}
	
	fscanf(fp, "%d", grado);  // primer número = grado del polinomio
	fscanf(fp, "%d", n);      // segundo número = cantidad de puntos
	
	*x = (double *)malloc((*n) * sizeof(double));
	*y = (double *)malloc((*n) * sizeof(double));
	
	for (int i = 0; i < *n; i++) {
		fscanf(fp, "%lf %lf", &(*x)[i], &(*y)[i]);
	}
	
	fclose(fp);
	return 1;
}

// Construye la matriz A y el vector b de las ecuaciones normales
void construirSistema(double *x, double *y, int n, int grado, double **A, double *b) {
	for (int row = 0; row <= grado; row++) {
		b[row] = 0.0;
		for (int i = 0; i < n; i++) {
			b[row] += y[i] * pow(x[i], row);
		}
		for (int col = 0; col <= grado; col++) {
			A[row][col] = 0.0;
			for (int i = 0; i < n; i++) {
				A[row][col] += pow(x[i], row + col);
			}
		}
	}
}

// Eliminación Gaussiana
void gaussElimination(double **A, double *b, double *a, int n) {
	for (int i = 0; i < n; i++) {
		// pivoteo simple (si el pivote es muy chico)
		if (fabs(A[i][i]) < 1e-12) {
			printf("Error: pivote cercano a cero.\n");
			return;
		}
		for (int j = i + 1; j < n; j++) {
			double factor = A[j][i] / A[i][i];
			for (int k = i; k < n; k++) {
				A[j][k] -= factor * A[i][k];
			}
			b[j] -= factor * b[i];
		}
	}
	
	// Sustitución regresiva
	for (int i = n - 1; i >= 0; i--) {
		a[i] = b[i];
		for (int j = i + 1; j < n; j++) {
			a[i] -= A[i][j] * a[j];
		}
		a[i] /= A[i][i];
	}
}

// Función para calcular ECM y coeficiente de correlación
void calcularECM_Correlacion(double *x, double *y, int n, int grado, double *coef,
	double *ecm, double *r) {
	double y_media = 0.0;
	for (int i = 0; i < n; i++) y_media += y[i];
	y_media /= n;
	
	*ecm = 0.0;
	double numerador_r = 0.0;
	double denom_x = 0.0;
	double denom_y = 0.0;
	double x_media = 0.0;
	
	for (int i = 0; i < n; i++) x_media += x[i];
	x_media /= n;
	
	for (int i = 0; i < n; i++) {
		// Valor predicho por el polinomio
		double y_pred = 0.0;
		for (int j = 0; j <= grado; j++) {
			y_pred += coef[j] * pow(x[i], j);
		}
		
		// ECM
		*ecm += pow(y[i] - y_pred, 2);
		
		// Coeficiente de correlación
		numerador_r += (x[i] - x_media) * (y[i] - y_media);
		denom_x += pow(x[i] - x_media, 2);
		denom_y += pow(y[i] - y_media, 2);
	}
	
	*ecm /= n;
	*r = numerador_r / sqrt(denom_x * denom_y);
}

int main() {
	double *x, *y;
	int n, grado;
	
	if (!leerDatos("RCM.txt", &x, &y, &n, &grado)) {
		return 1;
	}
	
	// Reservo memoria para A y b (corrección: A debe ser double **)
	double **A = (double **)malloc((grado + 1) * sizeof(double *));
	for (int i = 0; i <= grado; i++) {
		A[i] = (double *)malloc((grado + 1) * sizeof(double));
	}
	double *b = (double *)malloc((grado + 1) * sizeof(double));
	double *coef = (double *)malloc((grado + 1) * sizeof(double));
	
	// Construyo el sistema normal
	construirSistema(x, y, n, grado, A, b);
	
	// Resuelvo el sistema
	gaussElimination(A, b, coef, grado + 1);
	
	// Muestro el polinomio
	printf("Polinomio ajustado:\n f(x) = ");
	for (int i = 0; i <= grado; i++) {
		printf("%+lf*x^%d ", coef[i], i);
	}
	printf("\n");
	
	//calculo el ECM y coeficiente de correlación
	double ecm, r;
	calcularECM_Correlacion(x, y, n, grado, coef, &ecm, &r);
	printf("ECM = %lf\n", ecm);
	printf("Coeficiente de correlacion r = %lf\n", r);
	
	// Libero memoria
	for (int i = 0; i <= grado; i++) free(A[i]);
	free(A);
	free(b);
	free(coef);
	free(x);
	free(y);
	
	return 0;
}

