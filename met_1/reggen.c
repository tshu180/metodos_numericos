//regula falsi
#include <stdio.h>
#include <math.h>

// Función a evaluar
double f(double x) {
    return x*x - 2; // Ejemplo: raíz de x^2 - 2
}

int main() {
    double a = 1, b = 2, tol = 1e-5; 
    // a y b son los extremos del intervalo, se insertan valores iniciales
    // tol es la tolerancia, este tambien se puede modificar
    double fa = f(a), fb = f(b);
    // fa y fb son las evaluaciones de f en los extremos del intervalo
    double c, fc;
    // c es la aproximación de la raíz, fc es f(c), son variables auxiliares
    int i = 0, max_i = 12000;
    // max_i es el número máximo de iteraciones,se puede modificar
    // i es el contador de iteraciones

    // Verificamos cambio de signo
    if (fa * fb > 0) {
        printf("No hay cambio de signo en el intervalo [%f, %f]\n", a, b);
        return 1;
    }

    do {
        // Fórmula de Regula-Falsi
        c = (a * fb - b * fa) / (fb - fa);
        fc = f(c);
        i++;

        if (fabs(fc) < tol)  // Condición de convergencia
            break;

        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }

    } while (i < max_i);

    // Impresión de resultados
    printf("Raíz aproximada: %f\n", c);
    printf("Número de iteraciones: %d\n", i);

    return 0;
}