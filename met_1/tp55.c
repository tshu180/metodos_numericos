//biseccion
#include <stdio.h>
#include <math.h>

// Función que queremos resolver f(m) = 0
// En este caso, la velocidad de un paracaidista según la masa m
double f(double r) {
    double eta_obj = 0.3;   // eficiencia deseada (puedes cambiarla)
    double gamma = 1.4;     // gamma del gas (puedes cambiarlo)
    return r * log(1.0 / r) + pow(1.0 - r, gamma - 1) - eta_obj;
}

int main() {
    double a = 0, b = 1;   // intervalo inicial donde buscamos la raíz
    double tol = 1e-5;       // tolerancia para el error
    double c, c_viejo, error;
    int i = 0;               // contador de iteraciones

    // Verificamos si hay cambio de signo en el intervalo
    // Si f(a)*f(b) > 0, la raíz no está garantizada
    if(f(a)*f(b) > 0) {
        printf("No hay raíz en el intervalo [%f, %f]\n", a, b);
        return 1;
    }

    c_viejo = a;  // inicializamos c_viejo para el cálculo del error
    do {
        c = (a + b) / 2.0;  // punto medio del intervalo

        // Si encontramos exactamente la raíz
        if(f(c) == 0.0) {
            printf("Raíz encontrada: %f\n", c);
            return 0;
        }
        
        // Determinamos en qué subintervalo está la raíz
        if(f(a) * f(c) < 0) {
            b = c;  // la raíz está entre a y c
        } else {
            a = c;  // la raíz está entre c y b
        }

        // Calculamos el error aproximado como el cambio respecto a la iteración anterior
        error = fabs(c - c_viejo);
        c_viejo = c;  // actualizamos c_viejo
        i++;          // incrementamos el contador de iteraciones

    } while(error > tol);  // repetimos hasta que el error sea menor que la tolerancia

    // Mostramos resultados finales
    printf("Raíz aproximada: %f\n", c);
    printf("Número de iteraciones: %d\n", i);
    printf("Error aproximado: %f\n", error);

    return 0;
}
