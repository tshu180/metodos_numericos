#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// ----------------------- Definición de la función -----------------------
double f(double x, double y) {
    // Ecuación diferencial y' = f(x, y)
    return -2*x*y;  
}

// ----------------------- Método de Euler -----------------------
double euler(double (*f)(double,double), double x0, double xf, double y0, double h, const char* filename) {
    int n = (int)((xf - x0)/h);
    double *x = (double*)malloc((n+1)*sizeof(double));
    double *y = (double*)malloc((n+1)*sizeof(double));

    x[0] = x0;
    y[0] = y0;

    FILE *fp = fopen(filename, "w");
    if(!fp){ printf("Error al abrir archivo.\n"); return NAN; }
    fprintf(fp, "# x\t y\n");

    for(int i=0; i<n; i++){
        fprintf(fp, "%.6lf\t%.6lf\n", x[i], y[i]);
        y[i+1] = y[i] + h * f(x[i], y[i]);
        x[i+1] = x[i] + h;
    }

    fprintf(fp, "%.6lf\t%.6lf\n", x[n], y[n]);
    fclose(fp);
    double y_final = y[n];
    free(x); free(y);

    printf("Resultados Euler guardados en '%s'\n", filename);
    return y_final;
}

// ----------------------- Método de Heun -----------------------
double heun(double (*f)(double,double), double x0, double xf, double y0, double h, const char* filename) {
    int n = (int)((xf - x0)/h);
    double *x = (double*)malloc((n+1)*sizeof(double));
    double *y = (double*)malloc((n+1)*sizeof(double));

    x[0] = x0;
    y[0] = y0;

    FILE *fp = fopen(filename, "w");
    if(!fp){ printf("Error al abrir archivo.\n"); return NAN; }
    fprintf(fp, "# x\t y\n");

    for(int i=0; i<n; i++){
        fprintf(fp, "%.6lf\t%.6lf\n", x[i], y[i]);
        double k1 = f(x[i], y[i]);
        double k2 = f(x[i] + h, y[i] + h*k1);
        y[i+1] = y[i] + (h/2.0)*(k1 + k2);
        x[i+1] = x[i] + h;
    }

    fprintf(fp, "%.6lf\t%.6lf\n", x[n], y[n]);
    fclose(fp);
    double y_final = y[n];
    free(x); free(y);

    printf("Resultados Heun guardados en '%s'\n", filename);
    return y_final;
}

// ----------------------- Método del punto medio -----------------------
double punto_medio(double (*f)(double,double), double x0, double xf, double y0, double h, const char* filename) {
    int n = (int)((xf - x0)/h);
    double *x = (double*)malloc((n+1)*sizeof(double));
    double *y = (double*)malloc((n+1)*sizeof(double));

    x[0] = x0;
    y[0] = y0;

    FILE *fp = fopen(filename, "w");
    if(!fp){ printf("Error al abrir archivo.\n"); return NAN; }
    fprintf(fp, "# x\t y\n");

    for(int i=0; i<n; i++){
        fprintf(fp, "%.6lf\t%.6lf\n", x[i], y[i]);

        double k1 = f(x[i], y[i]);
        double xp = x[i] + h/2.0;
        double yp = y[i] + (h/2.0)*k1;

        y[i+1] = y[i] + h * f(xp, yp);
        x[i+1] = x[i] + h;
    }

    fprintf(fp, "%.6lf\t%.6lf\n", x[n], y[n]);
    fclose(fp);
    double y_final = y[n];
    free(x); free(y);

    printf("Resultados Punto Medio guardados en '%s'\n", filename);
    return y_final;
}

// ----------------------- Método de Runge-Kutta 4 -----------------------
double rk4(double (*f)(double,double), double x0, double xf, double y0, double h, const char* filename) {
    int n = (int)((xf - x0)/h);
    double *x = (double*)malloc((n+1)*sizeof(double));
    double *y = (double*)malloc((n+1)*sizeof(double));

    x[0] = x0;
    y[0] = y0;

    FILE *fp = fopen(filename, "w");
    if(!fp){ printf("Error al abrir archivo.\n"); return NAN; }
    fprintf(fp, "# x\t y\n");

    for(int i=0; i<n; i++){
        fprintf(fp, "%.6lf\t%.6lf\n", x[i], y[i]);
        double k1 = f(x[i], y[i]);
        double k2 = f(x[i] + h/2.0, y[i] + k1*h/2.0);
        double k3 = f(x[i] + h/2.0, y[i] + k2*h/2.0);
        double k4 = f(x[i] + h, y[i] + k3*h);
        y[i+1] = y[i] + (h/6.0)*(k1 + 2*k2 + 2*k3 + k4);
        x[i+1] = x[i] + h;
    }

    fprintf(fp, "%.6lf\t%.6lf\n", x[n], y[n]);
    fclose(fp);
    double y_final = y[n];
    free(x); free(y);

    printf("Resultados RK4 guardados en '%s'\n", filename);
    return y_final;
}

// ----------------------- Calculo del Factor de Convergencia -----------------------
double calcular_Q(double (*metodo)(double (*)(double,double), double, double, double, double, const char*),
                  double (*f)(double,double),
                  double x0, double xf, double y0, double h, const char* nombre_metodo) {

    double y1 = metodo(f, x0, xf, y0, h, "tmp1.txt");
    double y2 = metodo(f, x0, xf, y0, h/2.0, "tmp2.txt");
    double y3 = metodo(f, x0, xf, y0, h/4.0, "tmp3.txt");

    double Q = log(fabs((y1 - y2) / (y2 - y3))) / log(2.0);

    printf("\nFactor de convergencia Q (%s): %.6lf\n", nombre_metodo, Q);
    return Q;
}

// ----------------------- Selección de h o n -----------------------
void calcular_h_o_n(double x0, double xf, double *h, int *n){
    int opcion;
    printf("Seleccione:\n1) Ingresar h\n2) Ingresar n\nOpcion: ");
    scanf("%d",&opcion);
    
    switch(opcion){
        case 1:
            printf("Ingrese h: ");
            scanf("%lf", h);
            *n = (int)((xf - x0)/(*h));
            break;
        case 2:
            printf("Ingrese n: ");
            scanf("%d", n);
            *h = (xf - x0)/(*n);
            break;
        default:
            printf("Opcion invalida. Usando n=10 por defecto.\n");
            *n = 10;
            *h = (xf - x0)/(*n);
    }
}

// ----------------------- Selección de método -----------------------
int seleccionar_metodo(){
    int metodo;
    printf("\nSeleccione el metodo:\n1) Euler\n2) Heun\n3) Punto medio\n4) RK4 clasico\nOpcion: ");
    scanf("%d",&metodo);
    return metodo;
}

// ----------------------- Función principal -----------------------
int main(){
    double x0, xf, y0, h;
    int n;

    printf("Ingrese x0: "); scanf("%lf",&x0);
    printf("Ingrese xf: "); scanf("%lf",&xf);
    printf("Ingrese y(x0) = y0: "); scanf("%lf",&y0);

    calcular_h_o_n(x0, xf, &h, &n);
    int metodo = seleccionar_metodo();

    switch(metodo){
        case 1:
            euler(f, x0, xf, y0, h, "resultado_euler.txt");
            calcular_Q(euler, f, x0, xf, y0, h, "Euler");
            break;
        case 2:
            heun(f, x0, xf, y0, h, "resultado_heun.txt");
            calcular_Q(heun, f, x0, xf, y0, h, "Heun");
            break;
        case 3:
            punto_medio(f, x0, xf, y0, h, "resultado_punto_medio.txt");
            calcular_Q(punto_medio, f, x0, xf, y0, h, "Punto Medio");
            break;
        case 4:
            rk4(f, x0, xf, y0, h, "resultado_rk4.txt");
            calcular_Q(rk4, f, x0, xf, y0, h, "RK4");
            break;
        default:
            printf("Opcion invalida.\n");
    }

    return 0;
}
