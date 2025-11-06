#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Definir la función g(x)
double g(double x) {
    return pow(x,(x-cos(x)));
    //no existe una forma cerrada de esta funcion
}

// Aproximación de la derivada de g(x)
double gp(double x) {
    double h = 1e-3;
    return (g(x+h) - g(x)) / h;
}

int main() {
    double x0 = 10, x1, error; 
     // x0 es la aproximación inicial
     // x1 es la siguiente aproximación
     // error es el error aproximado
    double tol = 1e-12;  // tolerancia
    int max_iter = 1000;
    int i = 0;
    
    do {
        i++;
        if(fabs(gp(x0)) >= 1){  
            printf("No converge\n");
            return 1;
        }
        
        x1 = g(x0);
        error = fabs(x1 - x0);
        x0 = x1;
    } while (error > tol && i < max_iter);

    if (i == max_iter) {
        printf("No convergió después de %d iteraciones\n", max_iter);
    } else {
        printf("El punto fijo aproximado es x = %.6lf\n", x1);
    }

    return 0;
}

