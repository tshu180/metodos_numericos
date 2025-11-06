#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// ===============================================================
//      DEFINICIÓN DEL SISTEMA (EDITAR SEGÚN TU PRÁCTICA)
// ===============================================================

// Ejemplo de sistema:
// y1' = -2*x*y1 + y2
// y2' = -y1 + x

double f1(double x, double y1, double y2){
    return -2*x*y1 + y2;
}

double f2(double x, double y1, double y2){
    return -y1 + x;
}

/*
---------------------------------------------------------
PARA AGREGAR UNA 3° ECUACIÓN:
1) Declarar: double f3(double x, double y1, double y2, double y3){ ... }
2) Añadir un array y3[]
3) En cada método agregar: k1_3, k2_3, k3_3, k4_3 y su actualización
---------------------------------------------------------
*/


// ===============================================================
//                      EULER PARA SISTEMA
// ===============================================================
void euler_sistema(double (*f1)(double,double,double),
                   double (*f2)(double,double,double),
                   double x0, double xf,
                   double y10, double y20,
                   double h,
                   const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\n");

    for(int i = 0; i < n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\n", x[i], y1[i], y2[i]);

        double k1_1 = f1(x[i], y1[i], y2[i]);
        double k1_2 = f2(x[i], y1[i], y2[i]);

        y1[i+1] = y1[i] + h * k1_1;
        y2[i+1] = y2[i] + h * k1_2;
        x[i+1]  = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\n", x[n], y1[n], y2[n]);
    fclose(fp);

    free(x); free(y1); free(y2);
}


// ===============================================================
//                MÉTODO DEL PUNTO MEDIO PARA SISTEMA
// ===============================================================
void punto_medio(double (*f1)(double,double,double),
                 double (*f2)(double,double,double),
                 double x0, double xf,
                 double y10, double y20,
                 double h,
                 const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\n");

    for(int i = 0; i < n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\n", x[i], y1[i], y2[i]);

        double k1_1 = f1(x[i], y1[i], y2[i]);
        double k1_2 = f2(x[i], y1[i], y2[i]);

        double xp = x[i] + h/2;
        double y1p = y1[i] + (h/2)*k1_1;
        double y2p = y2[i] + (h/2)*k1_2;

        y1[i+1] = y1[i] + h * f1(xp, y1p, y2p);
        y2[i+1] = y2[i] + h * f2(xp, y1p, y2p);
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\n", x[n], y1[n], y2[n]);
    fclose(fp);

    free(x); free(y1); free(y2);
}


// ===============================================================
//                      HEUN PARA SISTEMA
// ===============================================================
void heun(double (*f1)(double,double,double),
          double (*f2)(double,double,double),
          double x0, double xf,
          double y10, double y20,
          double h,
          const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\n");

    for(int i = 0; i < n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\n", x[i], y1[i], y2[i]);

        double k1_1 = f1(x[i], y1[i], y2[i]);
        double k1_2 = f2(x[i], y1[i], y2[i]);

        double k2_1 = f1(x[i]+h, y1[i]+h*k1_1, y2[i]+h*k1_2);
        double k2_2 = f2(x[i]+h, y1[i]+h*k1_1, y2[i]+h*k1_2);

        y1[i+1] = y1[i] + (h/2.0)*(k1_1 + k2_1);
        y2[i+1] = y2[i] + (h/2.0)*(k1_2 + k2_2);
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\n", x[n], y1[n], y2[n]);
    fclose(fp);

    free(x); free(y1); free(y2);
}


// ===============================================================
//            RUNGE-KUTTA 4 CLÁSICO PARA SISTEMA
// ===============================================================
void rk4(double (*f1)(double,double,double),
         double (*f2)(double,double,double),
         double x0, double xf,
         double y10, double y20,
         double h,
         const char* filename)
{
    int n = (int)((xf-x0)/h);
    double *x = malloc((n+1)*sizeof(double));
    double *y1 = malloc((n+1)*sizeof(double));
    double *y2 = malloc((n+1)*sizeof(double));

    x[0] = x0;
    y1[0] = y10;
    y2[0] = y20;

    FILE *fp = fopen(filename, "w");
    fprintf(fp,"# x\t y1\t y2\n");

    for(int i = 0; i < n; i++){
        fprintf(fp,"%lf\t%lf\t%lf\n", x[i], y1[i], y2[i]);

        double k1_1 = f1(x[i], y1[i], y2[i]);
        double k1_2 = f2(x[i], y1[i], y2[i]);

        double k2_1 = f1(x[i] + h/2, y1[i] + h*k1_1/2, y2[i] + h*k1_2/2);
        double k2_2 = f2(x[i] + h/2, y1[i] + h*k1_1/2, y2[i] + h*k1_2/2);

        double k3_1 = f1(x[i] + h/2, y1[i] + h*k2_1/2, y2[i] + h*k2_2/2);
        double k3_2 = f2(x[i] + h/2, y1[i] + h*k2_1/2, y2[i] + h*k2_2/2);

        double k4_1 = f1(x[i] + h, y1[i] + h*k3_1, y2[i] + h*k3_2);
        double k4_2 = f2(x[i] + h, y1[i] + h*k3_1, y2[i] + h*k3_2);

        y1[i+1] = y1[i] + (h/6.0)*(k1_1 + 2*k2_1 + 2*k3_1 + k4_1);
        y2[i+1] = y2[i] + (h/6.0)*(k1_2 + 2*k2_2 + 2*k3_2 + k4_2);
        x[i+1] = x[i] + h;
    }

    fprintf(fp,"%lf\t%lf\t%lf\n", x[n], y1[n], y2[n]);
    fclose(fp);

    free(x); free(y1); free(y2);
}



// ===============================================================
//                           MAIN
// ===============================================================
int main(){
    double x0, xf, y10, y20, h;
    int metodo;

    printf("Ingrese x0: "); scanf("%lf",&x0);
    printf("Ingrese xf: "); scanf("%lf",&xf);
    printf("Ingrese y1(x0) = "); scanf("%lf",&y10);
    printf("Ingrese y2(x0) = "); scanf("%lf",&y20);
    printf("Ingrese h: "); scanf("%lf",&h);

    printf("\nSeleccione método:\n");
    printf("1) Euler\n2) Punto Medio\n3) Heun\n4) RK4\nOpcion: ");
    scanf("%d",&metodo);

    switch(metodo){
        case 1:
            euler_sistema(f1,f2,x0,xf,y10,y20,h,"euler.txt");
            break;
        case 2:
            punto_medio(f1,f2,x0,xf,y10,y20,h,"punto_medio.txt");
            break;
        case 3:
            heun(f1,f2,x0,xf,y10,y20,h,"heun.txt");
            break;
        case 4:
            rk4(f1,f2,x0,xf,y10,y20,h,"rk4.txt");
            break;
        default:
            printf("Método no válido.\n");
    }

    return 0;
}