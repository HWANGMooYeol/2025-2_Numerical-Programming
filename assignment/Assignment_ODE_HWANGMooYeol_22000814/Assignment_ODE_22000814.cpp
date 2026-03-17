/*------------------------------------------------------------------------------------------\
@ Numerical Programming  by Young-Keun Kim - Handong Global University

Author          : HWANG MooYeol
Created         : 01-04-2019
Modified        : 2025.11.14
Language/ver	: C in MSVS2017
Course			: Numerical Programming

Description     : Assignment 8 ODE IVP
/------------------------------------------------------------------------------------------*/

#define ASGN	8		// enter your assignment number
#define EVAL	0		// set 0


/*------------------------------------------------------------------------------------------*/
/*			MODIFY Path and name of Headerfiles										 		*/
/*------------------------------------------------------------------------------------------*/
#include "../../include/myNP_22000814.h"
#include "../../include/myMatrix_22000814.h"


/*------------------------------------------------------------------------------------------*/
/*			DEFINE ode model functions here											 		*/
/*------------------------------------------------------------------------------------------*/
// Problem1: RC circuit
double odeFunc_rc(const double t, const double v);

// Problem2: m-c-k system
void odeFunc_mck(double dYdt[], const double t, const double Y[]);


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


	unsigned int N = ((b - a) / h) + 1;
	double y_EU[200] = { 0 };				//Cannot use sytanx of  y_EU[N]={0};	
	double y_RK2[200] = { 0 };
	double y_RK3[200] = { 0 };

	// IVP initial values
	double y_init = 0;


	/*==========================================================================*/
	/*					Apply your numerical method algorithm					*/
	/*==========================================================================*/
	// Euler's Explicit Method (given)
	odeEU(y_EU, odeFunc_rc, a, b, h, y_init);

	//  Runge-Kutta 2nd order
	odeRK2(y_RK2, odeFunc_rc, a, b, h, y_init);

	//  Runge-Kutta 3rd order
	odeRK3(y_RK3, odeFunc_rc, a, b, h, y_init);



	/*==========================================================================*/
	/*							  Print your results							*/
	/*==========================================================================*/

	// Print outputs
	printf("----------------------------------------------------------------\n");
	printf("			       1st ODE - IVP  Results						\n");
	printf("----------------------------------------------------------------\n");

	printf("i\t t\t\t yEU\t\t yRK2\t\t yRK3\t \n\n");
	for (int i = 0; i < N; i++)
		printf("%d\t %0.5f\t %.5f\t %.5f\t %.5f\t \n", i, a + i * h, y_EU[i], y_RK2[i], y_RK3[i]);
	printf("\n");


/*------------------------------------------------------------------------------------------*/

	/*==========================================================================*/
	/*					Part 2:  2nd order ODE-IVP								*/
	/*--------------------------------------------------------------------------*/
	/*   - A simple m-c-k  response to sinusoidal force input					*/
	/*   - You can change the variable names									*/
	/*   - You can create additional functions									*/
	/*==========================================================================*/

	/*==========================================================================*/
	/*						Initialization										*/
	/*==========================================================================*/
	//Parameter Definitions
	double t0 = 0;
	double tf = 1;
	h = 0.01;
	N = (tf - t0) / h + 1;
	double Y[200] = { 0 };
	double V[200] = { 0 };

	// Initial values
	double y_initQ2 = 0;
	double v_initQ2 = 0.2;


	/*==========================================================================*/
	/*					Apply your numerical method algorithm					*/
	/*==========================================================================*/
	//  Runge-Kutta 2nd order
	sys2RK2(Y, V, odeFunc_mck, t0, tf, h, y_initQ2, v_initQ2);


	// Extra: Runge-Kutta 4th order
	//sys2RK4(Y, V, odeFunc_mck, t0, tf, h, y_initQ2, v_initQ2);


	/*==========================================================================*/
	/*							  Print your results							*/
	/*==========================================================================*/
	//
	printf("----------------------------------------------------------------\n");
	printf("			       2nd order ODE - IVP  Results					\n");
	printf("----------------------------------------------------------------\n");

	printf("i\t t\t\t Y\t\t V\t\t \n\n");
	// [YOUR CODE GOES HERE]
	// [YOUR CODE GOES HERE]
	// [YOUR CODE GOES HERE]
	for (int i = 0; i < N; i++) {
		printf("%d\t %0.5f\t %.5f\t %.5f\t \n", i, t0 + i * h, Y[i], V[i]);
	}
	printf("\n");



	system("pause");
	return 0;
}


/*------------------------------------------------------------------------------------------*/



/*==========================================================================*/
/*							  Function Definitions							*/
/*==========================================================================*/

// Gradient function for ODE - 1st order 
double odeFunc_rc(const double t, const double v)
{
	// Input:	 y, t
	// Output:	 dydt 

	// system modeling parameters 
	double tau = 0.01;
	double f = 100;
	double Vm = 1;
	double omega = 2 * PI * f;
	double dvdt = 0;

	// output
	// [YOUR CODE GOES HERE]	
	dvdt = -v / tau + (1 / tau) * Vm * cos(omega * t);
	
	return dvdt;
}


// Gradient function for ODE - 2nd order 
void odeFunc_mck(double dYdt[], const double t, const double Y[])
{
	// Input:	 vecY = [y; v], t
	// Output:	 dYdt = [dydt; dvdt]

	double y = Y[0];
	double v = Y[1];

	// system modeling parameters 
	double m = 1, k = 6.9, c = 10 * 0.7;
	double FinDC = 2,    f = 5;
	double Fin = FinDC * cos(2 * PI * f * t);


	// output
	// [YOUR CODE GOES HERE]	
	dYdt[0] = v;

	// [YOUR CODE GOES HERE]	
	dYdt[1] = 1 / m * (Fin - c * v - k * y);
}



