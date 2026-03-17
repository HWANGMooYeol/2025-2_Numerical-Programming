/*----------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol
Created          : 10-07-2025

Description      : Quiz 1 2025 
----------------------------------------------------------------*/



#include "stdio.h"
#include "stdlib.h"
#include <math.h>
// DO NOT Include your library "myNP.h"


double func_Q1(double x);
double dfunc_Q1(double x);
void printVec(double* vec, int size);

double newtonRaphson_Q1(double func(double x), double dfunc(double x), double x0, double tol);
void acceleration_Q2(double dy2dt2[], double t[], double y[], int m);
double nonlinear_secant_Q3(double func(double x), double x0, double h, double tol);



int main(int argc, char* argv[])
{

/*==========================================================================*/
/*						    Question 1. 									*/
/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                   Question 1.                  |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/	
	double x0_Q1 = 3.0;
	double tol = 1e-5;
	double sol_Q1 = 0;

	/************      Solve  &		Show Output			           ************/
	sol_Q1 = newtonRaphson_Q1(func_Q1, dfunc_Q1, x0_Q1, tol);
	printf("\n answer of Q1  x= %f\n\n", sol_Q1);
	printf("\n");



/*==========================================================================*/
/*						    Question 2. 									*/
/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                   Question 2.                  |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	int m_Q2 = 21;
	double t_Q2[21] = { 0 };
	for (int i = 0; i < m_Q2; i++) t_Q2[i] = 0.2 * i;
	double y_Q2[] = { -5.87, -4.23, -2.55, -0.89, 0.67, 2.09, 3.31, 4.31, 5.06, 5.55, 5.78, 5.77, 5.52, 5.08, 4.46, 3.72, 2.88, 2.00, 1.10, 0.23, -0.59 };
	double  dydt_Q2[21] = { 0 };
		
	/************      Solve  &	Show Output	   ************/	
	acceleration_Q2(dydt_Q2, t_Q2, y_Q2, m_Q2);
    printVec(dydt_Q2, m_Q2);




/*==========================================================================*/
/*						    Question 3. 									*/
/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                   Question 3.                  |");
	printf("\n**************************************************\n");

	double sol_Q3 = 0;
	double x0_Q3 = 2.0;
	double h = 0.01;
	tol = 1e-5;

	/************      Solve  &		Show Output			           ************/
    sol_Q3 = nonlinear_secant_Q3(func_Q1, x0_Q3, h, tol);
	printf("\nanswer of Q3 = %f\n\n", sol_Q3);


	system("pause");
	return 0;
}


/*==========================================================================*/
/*						MODIFY HERE  										*/
/*==========================================================================*/

/* Newton-Raphson Method without Passing a Function  */
double newtonRaphson_Q1(double func(double x), double dfunc(double x), double x0, double tol)
{
	float xn = x0;
	
	float ep = 1000;
	int Nmax = 1000;
	int k = 0;
	
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	while (tol < ep && k < Nmax) {

		xn = xn - (func(xn) / dfunc(xn));

		ep = fabs(xn);

		k++;

	}
    

	return xn;
}

void acceleration_Q2(double dy2dt2[], double t[], double y[], int m) {

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	double h= 0;

	h = t[1] - t[0];

	dy2dt2[0] = (y[0] - 2 * y[0 + 1] + y[0 + 2]) / (h * h);

	for (int i = 1; i < m - 1; i++) {

		dy2dt2[i] = (y[i -1] - 2 * y[i] + y[i+1]) / (h * h);

	}

	dy2dt2[m-1] = (y[m-1-2] - 2 * y[m-1 - 1] + y[m-1]) / (h * h);

}

double nonlinear_secant_Q3(double func(double x), double x0, double h, double tol) {

	float xn = x0;
    float ep = 1000;
    int Nmax = 1000;
    int k = 0;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here


	while (tol < ep && k < Nmax) {

		double df = (-3 * func(xn) + 4 * func(xn + h) - func(xn + (2 * h))) / (2 * h);

		xn = xn - (func(xn) / df);

		ep = fabs(xn);

		k++;

	}


	return xn;
}



/*==========================================================================*/
/*						Function Definitions	(Given), DON'T MODIFY     	*/
/*==========================================================================*/


double func_Q1(double x)
{
	double out = 0;

	out = 8 - (4.5 * (x - sin(x)));


	return out;
}

double dfunc_Q1(double x)
{
	double out = 0;
	out = -4.5 * (1 - cos(x));

	return out;
}

// print 1D vector
void printVec(double* vec, int size)
{
	for (int i = 0; i < size; i++)
		printf("Vector[%d] = %.1f \n", i, vec[i]);
	printf("\n");
}


