//metodo de biseccion
#include <stdio.h>
#include <math.h>

double f(double x) {
    return -2 + 7*x - 5*x*x + 6*x*x*x; 
}

int main() {
    double a = -2.0, b = 2.0, tol = 1e-5;
    double c, c_viejo, error;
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
        c_viejo = c;
        i++;

    }
    while(error > tol);
    printf("Raíz aproximada: %f\n", c);
    printf("Número de iteraciones: %d\n", i);
    printf("Error aproximado: %f\n", error);

    return 0;
}



