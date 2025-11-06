#include <stdio.h>
#include <math.h>

/*----------------------------------------------------------
   FUNCION: f(x)
   Define la función matemática que se desea integrar.
-----------------------------------------------------------*/
double f(double x) {
    return sqrt(1+pow(3*x*x,2));
}

/*----------------------------------------------------------
    FUNCION: simpson_compuesto
    Aplica la regla de Simpson compuesta para integrar f(x)
    en el intervalo [a, b] dividido en n subintervalos.
-----------------------------------------------------------*/
double simpson_compuesto(double a, double b, int n) {
	if (n % 2 != 0) {
		printf("n debe ser par para Simpson compuesta.\n");
		return 0;
	}
	
	double h = (b - a) / n;
	double suma = f(a) + f(b);
	
	for (int i = 1; i < n; i++) {
		double x = a + i*h;
		if (i % 2 == 0)
			suma += 2*f(x);
		else
			suma += 4*f(x);
	}
	
	return suma * h / 3;
}

/*----------------------------------------------------------
   FUNCION: mostrar_resultado
   Muestra la integral calculada
-----------------------------------------------------------*/
void mostrar_resultado(double I) {
    printf("\nResultado aproximado de la integral: %.6lf\n", I);
}

/*----------------------------------------------------------
   FUNCION PRINCIPAL
-----------------------------------------------------------*/
int main() {
    double a, b;
    int n;
    double resultado;
    printf("=== Metodo de Simpson Compuesto ===\n");

    printf("Ingrese el limite inferior a: ");
    scanf("%lf", &a);
    printf("Ingrese el limite superior b: ");
    scanf("%lf", &b);
    printf("Ingrese el numero de subintervalos n: ");
    scanf("%d", &n);

    resultado = simpson_compuesto(a, b, n);
    mostrar_resultado(resultado);

    return 0;
}
