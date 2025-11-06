/*
 * Programa: splinesCubicas.c
 * 
 * Descripción:
 * -------------
 * Este programa calcula los coeficientes de los splines cúbicos interpolantes para un conjunto de puntos dados.
 * Utiliza un sistema de ecuaciones lineales para determinar los coeficientes de los polinomios de cada intervalo,
 * resolviendo el sistema mediante eliminación gaussiana con pivoteo parcial.
 * 
 * Uso:
 * ----
 * 1. Prepare un archivo de texto llamado "datos.txt" en el mismo directorio que el ejecutable.
 * 2. El archivo debe tener el siguiente formato:
 *      - La primera línea contiene un número entero n, que indica la cantidad de puntos.
 *      - Las siguientes n líneas contienen dos números reales por línea: la coordenada x y la coordenada y de cada punto.
 * 
 *    Ejemplo de "datos.txt":
 *      4 // Número de puntos
 *      0.0 1.0 // Punto 1 (x0, y0)
 *      1.0 2.0
 *      2.0 0.0
 *      3.0 2.0
 * 
 * 
 * Funciones principales:
 * ----------------------
 * - splineCubicas: Llena la matriz de coeficientes y el vector independiente para el sistema de ecuaciones de los splines cúbicos.
 * - eliminacion_gaussiana: Resuelve el sistema de ecuaciones lineales usando eliminación gaussiana con pivoteo parcial.
 * 
 * Notas:
 * ------
 * - El programa asume que los valores de x están ordenados de menor a mayor y que no hay valores repetidos.
 * - Los coeficientes calculados corresponden a los polinomios de la forma:
 *      S_k(x) = a_k*x^3 + b_k*x^2 + c_k*x + d_k   para cada intervalo [x_k, x_{k+1}]
 *   Los coeficientes se imprimen en el orden en que aparecen en el vector solución.
 * - Si la matriz del sistema es singular, el programa lo indicará y no mostrará los coeficientes.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double **crear_matriz(int n) {
	double **A = malloc(n * sizeof(double *));
	A[0] = calloc(n * n, sizeof(double));
	for (int i = 1; i < n; i++) A[i] = A[0] + i * n;
	return A;
}

void imprimir_puntos(int n, double *x, double *y) {
	printf("\n--- Puntos cargados ---\n");
	printf(" i |      x[i]       |      y[i]\n");
	printf("-------------------------------\n");
	for (int i = 0; i < n; i++) {
		printf("%2d | %14.6lf | %14.6lf\n", i, x[i], y[i]);
	}
}

// --------- Spline c�bico natural ----------
void splineCubicas(int n, double *x, double *y, double **A, double *b) {
	int N = 4*(n-1);
	// 1. Condici�n de pasar por los puntos
	for(int k=0; k<n-1; k++){
		for(int j=0; j<4; j++){
			A[2*k][4*k+j]     = pow(x[k], 3-j);
			A[2*k+1][4*k+j]   = pow(x[k+1], 3-j);
		}
		b[2*k] = y[k];
		b[2*k+1] = y[k+1];
	}
	
	int fila = 2*(n-1);
	
	// 2. Continuidad de primera derivada en puntos internos
	for(int k=0; k<n-2; k++){
		// S_k'(x_{k+1}) - S_{k+1}'(x_{k+1}) = 0
		A[fila][4*k]     = 3*pow(x[k+1],2);
		A[fila][4*k+1]   = 2*x[k+1];
		A[fila][4*k+2]   = 1;
		A[fila][4*k+3]   = 0;
		
		A[fila][4*(k+1)]   = -3*pow(x[k+1],2);
		A[fila][4*(k+1)+1] = -2*x[k+1];
		A[fila][4*(k+1)+2] = -1;
		A[fila][4*(k+1)+3] = 0;
		
		b[fila] = 0;
		fila++;
	}
	
	// 3. Continuidad de segunda derivada en puntos internos
	for(int k=0; k<n-2; k++){
		// S_k''(x_{k+1}) - S_{k+1}''(x_{k+1}) = 0
		A[fila][4*k]     = 6*x[k+1];
		A[fila][4*k+1]   = 2;
		A[fila][4*k+2]   = 0;
		A[fila][4*k+3]   = 0;
		
		A[fila][4*(k+1)]   = -6*x[k+1];
		A[fila][4*(k+1)+1] = -2;
		A[fila][4*(k+1)+2] = 0;
		A[fila][4*(k+1)+3] = 0;
		
		b[fila] = 0;
		fila++;
	}
	
	// 4. Condici�n natural: segunda derivada en los extremos = 0
	// S_0''(x0) = 0
	A[fila][0] = 6*x[0];
	A[fila][1] = 2;
	b[fila] = 0;
	fila++;
	
	// S_{n-2}''(x_{n-1}) = 0
	A[fila][4*(n-2)]     = 6*x[n-1];
	A[fila][4*(n-2)+1]   = 2;
	A[fila][4*(n-2)+2]   = 0;
	A[fila][4*(n-2)+3]   = 0;
	b[fila] = 0;
}

// ---------- Eliminaci�n Gaussiana ----------
int eliminacion_gaussiana(int n, double **A, double *b, double *x, double *det) {
	int i,j,k,p;
	double aux, pivote=1e-12;
	*det = 1.0;
	
	for(i=0;i<n-1;i++){
		p=i;
		for(int l=i+1;l<n;l++){
			if(fabs(A[l][i])>fabs(A[p][i])) p=l;
		}
		if(fabs(A[p][i])<pivote) return 1;
		if(p!=i){
			for(int m=i;m<n;m++){ aux=A[p][m]; A[p][m]=A[i][m]; A[i][m]=aux; }
			aux=b[p]; b[p]=b[i]; b[i]=aux;
			*det*=-1.0;
		}
		for(j=i+1;j<n;j++){
			double factor=A[j][i]/A[i][i];
			for(k=i;k<n;k++) A[j][k]-=factor*A[i][k];
			b[j]-=factor*b[i];
		}
	}
	
	if(fabs(A[n-1][n-1])<pivote) return 1;
	
/*	for(i=n-1;i>=0;i--){*/
		double suma=b[i];
		for(j=i+1;j<n;j++) suma-=A[i][j]*x[j];
		x[i]=suma/A[i][i];
	}
	return 0;
}

// ---------- Main ----------
int main(){
	FILE *file=fopen("datos.txt","r");
	if(!file){ printf("No se pudo abrir el archivo.\n"); return 1;}
	
	int n; fscanf(file,"%d",&n);
	
	double *x_pts=malloc(n*sizeof(double));
	double *y_pts=malloc(n*sizeof(double));
	for(int i=0;i<n;i++) fscanf(file,"%lf %lf",&x_pts[i],&y_pts[i]);
	fclose(file);
	
	imprimir_puntos(n,x_pts,y_pts);
	
	int N=4*(n-1);
	double **A=crear_matriz(N);
	double *b=calloc(N,sizeof(double));
	double *coef=calloc(N,sizeof(double));
	double det;
	
	splineCubicas(n,x_pts,y_pts,A,b);
	
	if(eliminacion_gaussiana(N,A,b,coef,&det)==0){
		printf("\n--- Coeficientes por tramo ---\n");
		for(int k=0;k<n-1;k++){
			double a=coef[4*k];
			double b1=coef[4*k+1];
			double c=coef[4*k+2];
			double d=coef[4*k+3];
			printf("Tramo %d: S_%d(x) = %lf x^3 + %lf x^2 + %lf x + %lf\n",k,k,a,b1,c,d);
		}
	} else {
		printf("Matriz singular, no se puede resolver.\n");
	}
	
	free(A[0]); free(A);
	free(b); free(coef);
	free(x_pts); free(y_pts);
	
	return 0;
}
