/*----------------------------------------------------------------\
@ Numerical Programming by Young-Keun Kim - Handong Global University

Author           : YOUR NAME GOES HERE
Created          : 10-07-2025

Description      : Quiz 3 - ODE 2025 
----------------------------------------------------------------*/

#include "stdio.h"
#include "stdlib.h"
#include <math.h>
#define PI 3.14159265358979323846264338327950288419716939937510582
// DO NOT Include your library "myNP.h"

double odeFunc_rc(const double t, const double v);
void odeFunc_mck(double dYdt[], const double t, const double Y[]);

void odeRK2(double odeFunc(const double t, const double y), double y[], const double t0, const double tf, const double h, const double y0);
void odeRK3(double odeFunc(const double t, const double y), double y[], const double t0, const double tf, const double h, const double y0);
void sys2RK2(void odeFuncSys(double dYdt[], const double t, const double Y[]), double y1[], double y2[], const double t0, const double tf, const double h, const double y1_init, const double y2_init);



int main(int argc, char* argv[])
{
    /*------------------------------------------------------------------------------------------*/
    /*==========================================================================*/
    /*					Part 1:  1st order ODE-IVP (single equation)			*/
    /*--------------------------------------------------------------------------*/
    /*   - A simple RC circuit response to sinusoidal voltage input				*/
    /*   - You can change the variable names									*/
    /*   - You can create additional functions									*/
    /*==========================================================================*/

    /*==========================================================================*/
    /*						Initialization										*/
    /*==========================================================================*/
    // Initial Conditions
    double a = 0;
    double b = 0.1;
    double h = 0.001;

    double y_RK2[200] = {0};
    double y_RK3[200] = {0};

    // IVP initial values
    double y0 = 0;

    /*==========================================================================*/
    /*					Apply your numerical method algorithm					*/
    /*==========================================================================*/
    //  Runge-Kutta 2nd order
    odeRK2(odeFunc_rc, y_RK2, a, b, h, y0);

    //  Runge-Kutta 3rd order
    odeRK3(odeFunc_rc, y_RK3, a, b, h, y0);

    /*==========================================================================*/
    /*							  Print your results							*/
    /*==========================================================================*/

    // Print outputs
    printf("----------------------------------------------------------\n");
    printf("                1st ODE - IVP  Results						\n");
    printf("----------------------------------------------------------\n");

    printf("t\t yRK2\t\t yRK3\t \n\n");
    printf("%.1f\t %.5f\t %.5f\t \n", 1.0, y_RK2[100], y_RK3[100]);
    printf("\n");

    /*------------------------------------------------------------------------------------------*/

    /*==========================================================================*/
    /*					Part 2:  2nd order ODE-IVP	with mck 					*/
    /*--------------------------------------------------------------------------*/
    /*   - A simple m-c-k  response to sinusoidal force input					*/
    /*   - You can change the variable names									*/
    /*   - You can create additional functions									*/
    /*==========================================================================*/

    /*==========================================================================*/
    /*						Initialization										*/
    /*==========================================================================*/
    // Parameter Definitions
    double t0 = 0;
    double tf = 1;
    h = 0.01;
    double Y_RK2[200] = {0};
    double V_RK2[200] = {0};

    // Initial values
    double y_initQ2 = 0;
    double v_initQ2 = 0.2;

    /*==========================================================================*/
    /*					Apply your numerical method algorithm					*/
    /*==========================================================================*/
    //  Runge-Kutta 2nd order
    sys2RK2(odeFunc_mck, Y_RK2, V_RK2, t0, tf, h, y_initQ2, v_initQ2);

    /*==========================================================================*/
    /*							  Print your results							*/
    /*==========================================================================*/
    //
    printf("----------------------------------------------------------\n");
    printf("                2nd order ODE - IVP  Results		      \n");
    printf("----------------------------------------------------------\n");
    
    double dYdt_Q2[2] = {0}, Y_Q2[2] = {Y_RK2[100], V_RK2[100]};
    odeFunc_mck(dYdt_Q2, 1.0, Y_Q2);

    printf("t\t Y_RK2\t\t V_RK2\t\t Acc\t\t \n\n");
    printf("%.1f\t %0.5f\t %.5f\t %.5f\t \n", 1.0, Y_RK2[100], V_RK2[100], dYdt_Q2[1]);
    printf("\n");

    system("pause");
    return 0;
}


/*==========================================================================*/
/*						MODIFY HERE FROM HERE 										*/
/*==========================================================================*/

/*==========================================================================*/
/*					Part 1:  1st order ODE-IVP (single equation)			*/
/*--------------------------------------------------------------------------*/
void odeRK2(double odeFunc(const double t, const double y), double y[], const double t0, const double tf, const double h, const double y0) {
    
    double K1 = 0.0, K2 = 0.0, t2 = 0.0, y2 = 0.0;
    int N = (tf - t0) / h + 1;

    // [TO-DO] Add your code here
    double alpha = 1.0;
    double beta = alpha;
    double C1 = 0.5,  C2 = 0.5;

	double t = t0;
	y[0] = y0;

    for (int i = 0; i < N-1; i++) {
		K1 = odeFunc(t,y[i]);
		K2 = odeFunc(t + alpha * h, y[i] + beta * K1 * h);

		y[i + 1] = y[i] + (C1 * K1 + C2 * K2) * h;
		t = t + h;
    }



}

void odeRK3(double odeFunc(const double t, const double y), double y[], const double t0, const double tf, const double h, const double y0) {

    // [TO-DO] Add your code here
	double K1 = 0.0, K2 = 0.0, K3 = 0.0;
	int N = (tf - t0) / h + 1;

	double t = t0;
	y[0] = y0;

	for (int i = 0; i < N-1; i++) {
		K1 = odeFunc(t, y[i]);
		K2 = odeFunc(t + 0.5 * h, y[i] + 0.5 * K1 * h);
		K3 = odeFunc(t + h, y[i] -  K1 * h + 2*K2*h);

		y[i + 1] = y[i] + (1.0/6.0)*( K1 + 4* K2+ K3) * h;
		t = t + h;
	}

}

/*==========================================================================*/
/*					Part 2:  2nd order ODE-IVP								*/
/*--------------------------------------------------------------------------*/
void odeFunc_mck(double dYdt[], const double t, const double Y[]) {
    // Input:	 vecY = [y; z], t
    // Output:	 dYdt = [dydt; dvdt]

    // [TO-DO] Add your code here
    double m = 1, k = 6.9, c = 7;


    dYdt[0] = Y[1];
    dYdt[1] = (1/m)*(-k*Y[0]-c*Y[1]+(2*cos(2*PI*5*t)));
}

void sys2RK2(void odeFuncSys(double dYdt[], const double t, const double Y[]), double y1[], double y2[], const double t0, const double tf, const double h, const double y1_init, const double y2_init) {

    int N = (tf - t0) / h + 1;
    // [TO-DO] Add your code here
    double alpha = 1, beta = 1;
    double C1 = 1 - (1 / (2 * alpha));
    double C2 = 1 / (2 * alpha);

    double dYdt1[2] = { 0 };
    double dYdt2[2] = { 0 };
    double Y[2] = { 0 };
    double Ky1 = 0, Kz1 = 0, Ky2 = 0, Kz2 = 0;

    double ti = t0;	
    y1[0] = y1_init;
    y2[0] = y2_init;


    for (int i = 0; i < N-1; i++) {
        Y[0] = y1[i];
        Y[1] = y2[i];

        odeFuncSys(dYdt1, ti, Y);

        Ky1 = dYdt1[0];
        Kz1 = dYdt1[1];  

        Y[0] = Y[0] + Ky1 * h; 
        Y[1] = Y[1] +  Kz1 * h;  

        odeFuncSys(dYdt2, ti + h, Y);
        Ky2 = dYdt2[0];
        Kz2 = dYdt2[1]; 

        y1[i + 1] = y1[i] + (C1 * Ky1 + C2 * Ky2) * h;
        y2[i + 1] = y2[i] + (C1 * Kz1 + C2 * Kz2) * h;			

        ti = ti + h;
    
    }

}



/*==========================================================================*/
/*						Function Definitions	(Given), DON'T MODIFY     	*/
/*==========================================================================*/
double odeFunc_rc(const double t, const double v) {
    // Input:	 y, t
    // Output:	 dydt

    // system modeling parameters
    double tau = 0.01;
    double f = 100;
    double Vm = 1;
    double omega = 2 * PI * f;
    double dvdt = 0;

    // output
    dvdt = (Vm * cos(omega * t) - v) / tau;

    return dvdt;
}
