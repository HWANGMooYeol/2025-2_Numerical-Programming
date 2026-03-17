/*------------------------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author          : HWANG MooYeol
Created         : 01-04-2019
Modified        : 09-19-2025
Language/ver	: C in MSVS2017
Course		: Numerical Programming

Description      : Asignment Differentiation.cpp
-------------------------------------------------------------------------------*/

#include "stdio.h"
#include "stdlib.h"

#include "../../include/myNP_22000814.h"

double myFunc(const double x);

int main(int argc, char* argv[])
{

	/*==========================================================================*/
	/*   Part 1 -     Differentiation from discrete dataset points              */
	/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                     PART 1.                    |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	int m = 12;
	double x[] = {-1, -0.5, 0, 0.5, 1, 1.5, 2, 2.5, 3, 3.5, 4, 4.5 };
	double y[] = { -3.632, - 0.3935, 1, 0.6487, - 1.282, - 4.518, - 8.611, - 12.82, - 15.91, - 15.88, - 9.402, 9.017 };
	double  dxdt[12] = { 0 };

	/************      Solve  &	Show Output	   ************/
	// Differentiation from discrete dataset points

	// [YOUR CODE GOES HERE]
	gradient1D(x, y,  dxdt, m);
	printVec(dxdt, m);



	/*==========================================================================*/
	/*   Part 2 -     Differentiation from a function                           */
	/*==========================================================================*/


	printf("\n**************************************************");
	printf("\n|                     PART 2.                    |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	int m2 = 21;
	
	double dydx[21] = { 0 };

	double x2[21] = { 0 };
	for (int i = 1; i < m2; i++) 
		x2[i] = x2[i - 1] + 0.2;


	/************      Solve  &	Show Output	   ************/
	// Estimate differentiation from the user defined function 

	// [YOUR CODE GOES HERE]
	gradientFunc(myFunc, x2, dydx, m2);
	printVec(dydx, m2);


	/*==========================================================================*/
	/*   Part 3 -     Create a function for 2nd order differentiation using discrete points                         */
	/*==========================================================================*/


	printf("\n**************************************************");
	printf("\n|                     PART 3.                    |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	int m3 = 21;

	double dy2dx2[21] = { 0 };

	double x3[21] = { 0 };
	for (int i = 1; i < m3; i++)
		x3[i] = x3[i-1] + 0.2;

	double y3[21] = { 0 };

	for (int j = 0; j < m3; j++)
		y3[j] = myFunc(x3[j]);



	/************      Solve  &	Show Output	   ************/
	// Estimate differentiation from the user defined function 

	// [YOUR CODE GOES HERE]
	acceleration(x3, y3, dy2dx2, m3);
	printVec(dy2dx2, m3);


	system("pause");
	return 0;
}


// User defined function:  example  y=x*x
// Modify to User Function
double myFunc(const double x) {
	return  x * x * x ;
}
