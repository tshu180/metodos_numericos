#include <stdio.h>
#include <math.h>
#include <stdlib.h>
//newton raphson

// Definir la función g(x)
double g(double x) {
    float r=10;
    float vs=0.638*((4.0/3.0)*M_PI*pow(r,3)); //vsumergido
    return ((M_PI*pow(x,2))/3)*(3*r-x)-vs; //vmax-vs-;
    
}

// Aproximación de la derivada de g(x)
double gp(double x) {
    double h = 1e-5;
    return (g(x+h) - g(x)) / h;
}

int main() {
    double x0 = 5, x1, error; 
     // x0 es la aproximación inicial
     // x1 es la siguiente aproximación
     // error es el error aproximado
    double tol = 1e-12;  
    // tolerancia
    int max_iter = 10000;
    int i = 0;
    
    do {
        if(fabs(gp(x0)) < 1e-4){  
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
        printf("El punto fijo aproximado es x = %.6lf\n", x1);
    }

    return 0;
}

