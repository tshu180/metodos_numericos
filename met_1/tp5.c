//regula-falsi
#include <stdio.h>
#include <math.h>

// Función a resolver: f(r) = r*ln(1/r) + (1-r)^(gamma-1) - eta_obj
// r es la relación T1/T2, gamma y eta_obj son constantes.
double f(double r) {
    double eta_obj = 0.3;   // eficiencia deseada (puedes cambiarla)
    double gamma = 1.4;     // gamma del gas (puedes cambiarlo)
    return r * log(1.0 / r) + pow(1.0 - r, gamma - 1) - eta_obj;
}

int main() {
    // Intervalo inicial de búsqueda para r = T1/T2
    double a = 0.01, b = 0.99; 
    double tol = 1e-5;        // tolerancia para la convergencia
    int max_i = 10000;         // número máximo de iteraciones
    int i = 0;                 // contador de iteraciones
    double fa = f(a);          // valor de la función en el extremo izquierdo
    double fb = f(b);          // valor de la función en el extremo derecho
    double c, fc;              // c = punto aproximado, fc = f(c)

    // Verificamos si hay cambio de signo en el intervalo
    // Si fa*fb > 0, la raíz puede no estar dentro del intervalo
    if (fa * fb > 0) {
        printf("No hay cambio de signo en el intervalo.\n");
        return 1;
    }

    // Bucle principal del método Regula-Falsi
    do {
        // Fórmula de Regula-Falsi para aproximar la raíz
        c = (a * fb - b * fa) / (fb - fa);
        fc = f(c);  // evaluamos la función en el nuevo punto
        i++;        // incrementamos contador de iteraciones

        // Comprobamos si la aproximación es suficientemente buena
        if (fabs(fc) < tol)
            break;  // si es menor que la tolerancia, salimos del bucle

        // Actualizamos los extremos del intervalo según el cambio de signo
        if (fa * fc < 0) {  // la raíz está entre a y c
            b = c;
            fb = fc;
        } else {            // la raíz está entre c y b
            a = c;
            fa = fc;
        }

    } while (i < max_i);  // repetimos hasta convergencia o máximo de iteraciones

    // Mostramos el resultado final
    printf("Raíz aproximada r = T1/T2: %f\n", c);
    printf("Número de iteraciones: %d\n", i);

    return 0;
}
