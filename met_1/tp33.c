//metodo regula-falsi
#include <stdio.h>
#include <math.h>

double f(double m) {
    double g = 9.81; 
    double c = 14; 
    double v = 35; 
    double t = 7; 
    return (g * m / c) * (1.0 - exp(-(c / m) * t)) - v;
}

int main(){
    double a = 0, b = 100, tol = 1e-5, fa=(f(a)), fb=(f(b));
    double c, fc;
    int i = 0, max_i = 12000;

    if (f(a) * f(b) > 0) {
        printf("No hay cambio de signo en el intervalo.\n");
        return 1;
    }

    do {
        c = (a * f(b) - b * f(a)) / (f(b) - f(a));
        i++;


        if (fabs(f(c)) < tol)
            break;

        if (f(a) * f(c) < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
        
    } while (i < max_i);

     printf("Raíz aproximada: %f\n", c);
    printf("Número de iteraciones: %d\n", i);

    
}