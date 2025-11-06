#include <stdio.h>
#include <math.h>
#include <stdlib.h>
//newton raphson

// Definir la función g(x)
double g(double x) {
    //g (x) = x*n − A, con n = 2, 3 con un A cualquiera
    return 4*pow(x,3)-52*pow(x,2)+160*x-100; // ejemplo de función con n=2, hay q despejar x
    
}

// Aproximación de la derivada de g(x)
double gp(double x) {
    double h = 1e-3;
    return (g(x+h) - g(x)) / h;
}

int main() {
    double x0 = 1, x1, error; 
     // x0 es la aproximación inicial
     // x1 es la siguiente aproximación
     // error es el error aproximado
    double tol = 1e-9;  
    // tolerancia
    int max_iter = 10000;
    int i = 0;
    
    do {

        if(fabs(gp(x0)) < 1e-4){  //esto tmb cambian en nr
            printf("Error\n");
            return 1;
        }
        x1 = x0 - g(x0)/gp(x0); //formula de newton raphson
        error = fabs(x1 - x0);
        x0 = x1;
        i++;
    } while (error > tol && i < max_iter);

    if (i == max_iter) {
        printf("No convergió después de %d iteraciones\n", max_iter);
    } else {
        printf("El NR aproximado es x = %.6lf\n", x1);
        printf("La cant de iteraciones es de = %d\n", i);
    }

    return 0;
}

