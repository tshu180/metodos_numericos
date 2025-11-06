
// Implementación del método de bisección en C
#include <stdio.h>
#include <math.h>

double f(double x) { //sebe ser siempre de 1 variable
	return //funcion a evaluar; 
}

int main() {
	double a = -2.0, b = 2.0, tol = 1e-5; //a y b son los extremos del intervalo
	double c, c_viejo, error, error_porcentual;
	int i=0;
	
	if(f(a)*f(b) > 0) {
		printf("No hay raíz en el intervalo [%f, %f]\n", a, b);
		return 1;
	}
	c_viejo = a;
	do{
		c = (a + b) / 2.0;
		
		if(f(c) == 0.0) {
			printf("Raíz encontrada: %f\n", c);
			return 0;
		}
		
		if(f(a) * f(c) < 0) {
			b = c;
		}
		else {
			a = c;
		}
		error = fabs(c - c_viejo);
		error_porcentual = fabs((c - c_viejo) / c) * 100.0;
		c_viejo = c;
		i++;
		
	}
	while(error > tol);
	
	//impresion de resultados
	printf("Raíz aproximada: %f\n", c);
	printf("Número de iteraciones: %d\n", i);
	printf("Error aproximado: %f\n", error);
	printf("Error porcentual: %f%%\n", error_porcentual);
	
	return 0;
}

