/*------------------------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author          : HWANG MooYeol
Created         : 01-04-2019
Modified        : 09-19-2025
Language/ver	: C in MSVS2017
Course		: Numerical Programming

Description      : [Tutorial]Differentiation.cpp
-------------------------------------------------------------------------------*/

#include "stdio.h"
#include "stdlib.h"

#include "../../include/myNP_22000814.h"

double myFunc(const double x);

void gradient1D(double _x[], double _y[], double dydx[], int m) {


	for (int i = 0; i < m - 1; i++) {

		dydx[i] = (_y[i + 1] - _y[i]) / (_x[i + 1] - _x[i]);
	}

	dydx[m - 1] = (_y[m - 1] - _y[m - 2]) / (_x[m - 1] - _x[m - 2]);
}

void gradientFunc(double func(const double x), double _x[], double dydx[], int m) {

	for (int i = 0; i < m - 1; i++) {

		dydx[i] = (func(_x[i + 1]) - func(_x[i])) / (_x[i + 1] - _x[i]);
	}

	dydx[m - 1] = (func(_x[m - 1]) - func(_x[m - 2])) / (_x[m - 1] - _x[m - 2]);

}


int main(int argc, char* argv[])
{

	/*==========================================================================*/
	/*   Part 1 -     Differentiation from discrete dataset points              */
	/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                     PART 1.                    |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	int m = 21;
	double t[21] = { 0 };
	for (int i = 0; i < m; i++) t[i] = 0.2 * i;

	double x[] = { -5.87, -4.23, -2.55, -0.89, 0.67, 2.09, 3.31, 4.31, 5.06, 5.55, 5.78, 5.77, 5.52, 5.08, 4.46, 3.72, 2.88, 2.00, 1.10, 0.23, -0.59 };
	double  dxdt[21] = { 0 };

	/************      Solve  &	Show Output	   ************/
	// Differentiation from discrete dataset points

	// [YOUR CODE GOES HERE]
	gradient1D(t, x, dxdt, m);
	printVec(dxdt, m);



	/*==========================================================================*/
	/*   Part 2 -     Differentiation from a function                           */
	/*==========================================================================*/


	printf("\n**************************************************");
	printf("\n|                     PART 2.                    |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	double xin = 2.5;
	double dydx[21] = { 0 };  // m=21 points

	// User defined function F(x)
	double y = myFunc(xin);
	printf("\n y=myFun(xin) = %f \n\n", y);


	/************      Solve  &	Show Output	   ************/
	// Estimate differentiation from the user defined function 

	// [YOUR CODE GOES HERE]
	gradientFunc(myFunc, t, dydx, m);
	printVec(dydx, m);


	system("pause");
	return 0;
}


// User defined function:  example  y=x*x
// Modify to User Function
double myFunc(const double x) {
	return  x * x * x;
}
