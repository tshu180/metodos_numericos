#include <stdio.h>
#include <math.h>

/*----------------------------------------------------------
   FUNCION: f(x)
   Define la función matemática que se desea integrar.
-----------------------------------------------------------*/
double f(double x) {
    return sin(2*x)*exp(-x);
}

/*----------------------------------------------------------
   FUNCION: trapecio_compuesto
   Aplica la regla del trapecio compuesta para integrar f(x)
   en el intervalo [a, b] dividido en n subintervalos.
-----------------------------------------------------------*/
double trapecio_compuesto(double a, double b, int n) {
    double h, suma;

    h = (b - a) / n;            // ancho del subintervalo
    suma = f(a) + f(b);         // extremos

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        suma += 2 * f(x);       // suma de términos intermedios
    }

    double I = (b - a) * suma / (2 * n);
    return I;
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

    printf("=== Metodo del Trapecio Compuesto ===\n");

    printf("Ingrese el limite inferior a: ");
    scanf("%lf", &a);
    printf("Ingrese el limite superior b: ");
    scanf("%lf", &b);
    printf("Ingrese el numero de subintervalos n: ");
    scanf("%d", &n);

    resultado = trapecio_compuesto(a, b, n);
    mostrar_resultado(resultado);

    return 0;
}
