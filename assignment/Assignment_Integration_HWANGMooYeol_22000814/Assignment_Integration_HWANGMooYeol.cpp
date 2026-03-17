/*------------------------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author          : HWANG MooYeol
Created         : 01-04-2019
Modified        : 2025.10.05
Language/ver	: C in MSVS2017
Course		: Numerical Programming

Description      : Asignment Integration.cpp
-------------------------------------------------------------------------------*/

#include "stdio.h"
#include "stdlib.h"

#include "../../include/myNP_22000814.h"

double myFunc(const double x);

double probFunc(const double x);

int main(int argc, char* argv[])
{

	/*==========================================================================*/
	/*   Part 1_1 -    Integration from discrete dataset points  (Simpson13)            */
	/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                     PART 1_1.                  |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	double sol;
	double x[] = { 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60 };
	double y[] = { 0, 3, 8, 20, 33, 42, 40, 48, 60, 12, 8, 4, 3 };
	int m = (sizeof(x) / sizeof(x[0])) - 1;

	/************      Solve  &	Show Output	   ************/
	// Differentiation from discrete dataset points

	// [YOUR CODE GOES HERE]

	printf("Result:\n");
	sol = simpson13(x, y, m);

	printf("Solution: %f \t", sol);
	printf("\n");



	/*==========================================================================*/
	/*   Part 1_2 -     Integration from a discrete dataset points  (Simpson38)                   */
	/*==========================================================================*/


	printf("\n**************************************************");
	printf("\n|                     PART 1_2.                  |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	double sol2;


	/************      Solve  &	Show Output	   ************/

	// [YOUR CODE GOES HERE]
	printf("Result:\n");
	sol2 = simpson38(x, y, m);

	printf("Solution: %f \t", sol2);
	printf("\n");
	


	/*==========================================================================*/
	/*   Part 1_3 -     Integration from a function  (Simpson18 + Simpson38)                         */
	/*==========================================================================*/


	printf("\n**************************************************");
	printf("\n|                     PART 1_3.                  |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	double sol3;
	double sol4;
	int N1 = 12;
	int N2 = 13;


	/************      Solve  &	Show Output	   ************/

	// [YOUR CODE GOES HERE]
	printf("Result:\n");
	sol3 = integral(myFunc, -1, 1, N1);
	sol4 = integral(myFunc, -1, 1, N2);

	printf("Solution for N =12: %f \t", sol3);
	printf("\n");

	printf("Solution for N =13: %f \t", sol4);
	printf("\n");


	/*==========================================================================*/
	/*   Part 2 -   Engineering problem                   */
	/*==========================================================================*/


	printf("\n**************************************************");
	printf("\n|                     PART 2.                    |");
	printf("\n**************************************************\n");

	/************      Variables declaration & initialization      ************/
	


	/************      Solve  &	Show Output	   ************/
	double sol5;
	double sol6;
	double a = 0;
	double b = 30;
	double h1 = 0.05;
	int N = (b-a)/h1;
	// [YOUR CODE GOES HERE]
	printf("Result:\n");
	sol5 = integral(probFunc, a, b, N);
	sol6 = sol5 / sin(5.710593137 * PI / 180.0);


	printf("Solution for Engineering problem: wind force F = %f ,\n            tensile force T = F / sin(5.71deg) = %f \t", sol5, sol6);
	printf("\n");
	


	system("pause");
	return 0;
}


// User defined function:  example  y=x*x
// Modify to User Function
double myFunc(const double x) {
	return  sqrt(1 - pow(x,2));
}

double probFunc(const double x) {
	return  200*(x/(5+x))*exp(-(2*x)/30);
}
