#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// ===============================================================
//      DEFINICIÓN DEL SISTEMA DE 3 ECUACIONES (EDITAR ACÁ)
// ===============================================================
//
// Ejemplo genérico:
// y1' = -2*x*y1 + y2
// y2' = -y1 + x + y3
// y3' = y1 - 2*y2
//
// Podés cambiar las ecuaciones según tu práctica.

double f1(double x, double y1, double y2, double y3){
    return -2*x*y1 + y2;
}

double f2(double x, double y1, double y2, double y3){
    return -y1 + x + y3;
}

double f3(double x, double y1, double y2, double y3){
    return y1 - 2*y2;
}


// ===============================================================
//                  EULER PARA SISTEMA 3x3
// ===============================================================
void euler_sistema(double (*f1)(double,double,double,double),
                   double (*f2)(double,double,double,double),
                   double (*f3)(double,double,double,double),
                   double x0, double xf,
                   double y10, double y20, double y30,
                   double h,
                   const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));
    double *y3 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;
    y3[0] = y30;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\t y3\n");

    for(int i=0; i<n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[i], y1[i], y2[i], y3[i]);

        double k1_1 = f1(x[i], y1[i], y2[i], y3[i]);
        double k1_2 = f2(x[i], y1[i], y2[i], y3[i]);
        double k1_3 = f3(x[i], y1[i], y2[i], y3[i]);

        y1[i+1] = y1[i] + h*k1_1;
        y2[i+1] = y2[i] + h*k1_2;
        y3[i+1] = y3[i] + h*k1_3;
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[n], y1[n], y2[n], y3[n]);
    fclose(fp);

    free(x); free(y1); free(y2); free(y3);
}


// ===============================================================
//              MÉTODO DEL PUNTO MEDIO PARA 3 ECUACIONES
// ===============================================================
void punto_medio(double (*f1)(double,double,double,double),
                 double (*f2)(double,double,double,double),
                 double (*f3)(double,double,double,double),
                 double x0, double xf,
                 double y10, double y20, double y30,
                 double h,
                 const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));
    double *y3 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;
    y3[0] = y30;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\t y3\n");

    for(int i=0; i<n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[i], y1[i], y2[i], y3[i]);

        double k1_1 = f1(x[i], y1[i], y2[i], y3[i]);
        double k1_2 = f2(x[i], y1[i], y2[i], y3[i]);
        double k1_3 = f3(x[i], y1[i], y2[i], y3[i]);

        double xp = x[i] + h/2;
        double y1p = y1[i] + (h/2)*k1_1;
        double y2p = y2[i] + (h/2)*k1_2;
        double y3p = y3[i] + (h/2)*k1_3;

        y1[i+1] = y1[i] + h * f1(xp, y1p, y2p, y3p);
        y2[i+1] = y2[i] + h * f2(xp, y1p, y2p, y3p);
        y3[i+1] = y3[i] + h * f3(xp, y1p, y2p, y3p);
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[n], y1[n], y2[n], y3[n]);
    fclose(fp);

    free(x); free(y1); free(y2); free(y3);
}


// ===============================================================
//                      HEUN PARA 3 ECUACIONES
// ===============================================================
void heun(double (*f1)(double,double,double,double),
          double (*f2)(double,double,double,double),
          double (*f3)(double,double,double,double),
          double x0, double xf,
          double y10, double y20, double y30,
          double h,
          const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));
    double *y3 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;
    y3[0] = y30;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\t y3\n");

    for(int i=0; i<n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[i], y1[i], y2[i], y3[i]);

        double k1_1 = f1(x[i], y1[i], y2[i], y3[i]);
        double k1_2 = f2(x[i], y1[i], y2[i], y3[i]);
        double k1_3 = f3(x[i], y1[i], y2[i], y3[i]);

        double k2_1 = f1(x[i]+h, y1[i]+h*k1_1, y2[i]+h*k1_2, y3[i]+h*k1_3);
        double k2_2 = f2(x[i]+h, y1[i]+h*k1_1, y2[i]+h*k1_2, y3[i]+h*k1_3);
        double k2_3 = f3(x[i]+h, y1[i]+h*k1_1, y2[i]+h*k1_2, y3[i]+h*k1_3);

        y1[i+1] = y1[i] + (h/2.0)*(k1_1 + k2_1);
        y2[i+1] = y2[i] + (h/2.0)*(k1_2 + k2_2);
        y3[i+1] = y3[i] + (h/2.0)*(k1_3 + k2_3);
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[n], y1[n], y2[n], y3[n]);
    fclose(fp);

    free(x); free(y1); free(y2); free(y3);
}


// ===============================================================
//                  RUNGE-KUTTA 4 CLÁSICO PARA 3 ECUACIONES
// ===============================================================
void rk4(double (*f1)(double,double,double,double),
         double (*f2)(double,double,double,double),
         double (*f3)(double,double,double,double),
         double x0, double xf,
         double y10, double y20, double y30,
         double h,
         const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));
    double *y3 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;
    y3[0] = y30;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\t y3\n");

    for(int i=0; i<n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[i], y1[i], y2[i], y3[i]);

        double k1_1 = f1(x[i], y1[i], y2[i], y3[i]);
        double k1_2 = f2(x[i], y1[i], y2[i], y3[i]);
        double k1_3 = f3(x[i], y1[i], y2[i], y3[i]);

        double k2_1 = f1(x[i]+h/2, y1[i]+h*k1_1/2, y2[i]+h*k1_2/2, y3[i]+h*k1_3/2);
        double k2_2 = f2(x[i]+h/2, y1[i]+h*k1_1/2, y2[i]+h*k1_2/2, y3[i]+h*k1_3/2);
        double k2_3 = f3(x[i]+h/2, y1[i]+h*k1_1/2, y2[i]+h*k1_2/2, y3[i]+h*k1_3/2);

        double k3_1 = f1(x[i]+h/2, y1[i]+h*k2_1/2, y2[i]+h*k2_2/2, y3[i]+h*k2_3/2);
        double k3_2 = f2(x[i]+h/2, y1[i]+h*k2_1/2, y2[i]+h*k2_2/2, y3[i]+h*k2_3/2);
        double k3_3 = f3(x[i]+h/2, y1[i]+h*k2_1/2, y2[i]+h*k2_2/2, y3[i]+h*k2_3/2);

        double k4_1 = f1(x[i]+h, y1[i]+h*k3_1, y2[i]+h*k3_2, y3[i]+h*k3_3);
        double k4_2 = f2(x[i]+h, y1[i]+h*k3_1, y2[i]+h*k3_2, y3[i]+h*k3_3);
        double k4_3 = f3(x[i]+h, y1[i]+h*k3_1, y2[i]+h*k3_2, y3[i]+h*k3_3);

        y1[i+1] = y1[i] + (h/6.0)*(k1_1 + 2*k2_1 + 2*k3_1 + k4_1);
        y2[i+1] = y2[i] + (h/6.0)*(k1_2 + 2*k2_2 + 2*k3_2 + k4_2);
        y3[i+1] = y3[i] + (h/6.0)*(k1_3 + 2*k2_3 + 2*k3_3 + k4_3);
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\t%lf\n", x[n], y1[n], y2[n], y3[n]);
    fclose(fp);

    free(x); free(y1); free(y2); free(y3);
}


// ===============================================================
//                              MAIN
// ===============================================================
int main(){
    double x0, xf, y10, y20, y30, h;
    int metodo;

    printf("Ingrese x0: "); scanf("%lf",&x0);
    printf("Ingrese xf: "); scanf("%lf",&xf);
    printf("Ingrese y1(x0): "); scanf("%lf",&y10);
    printf("Ingrese y2(x0): "); scanf("%lf",&y20);
    printf("Ingrese y3(x0): "); scanf("%lf",&y30);
    printf("Ingrese h: "); scanf("%lf",&h);

    printf("\nSeleccione método:\n");
    printf("1) Euler\n2) Punto Medio\n3) Heun\n4) RK4\nOpcion: ");
    scanf("%d",&metodo);

    switch(metodo){
        case 1:
            euler_sistema(f1,f2,f3,x0,xf,y10,y20,y30,h,"euler.txt");
            break;
        case 2:
            punto_medio(f1,f2,f3,x0,xf,y10,y20,y30,h,"punto_medio.txt");
            break;
        case 3:
            heun(f1,f2,f3,x0,xf,y10,y20,y30,h,"heun.txt");
            break;
        case 4:
            rk4(f1,f2,f3,x0,xf,y10,y20,y30,h,"rk4.txt");
            break;
        default:
            printf("Método no válido.\n");
    }

    printf("\nResultados guardados en archivo de salida.\n");
    return 0;
}
