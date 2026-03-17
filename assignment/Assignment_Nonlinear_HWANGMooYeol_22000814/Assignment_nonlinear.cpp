/*------------------------------------------------------------------------------------------\
@ Numerical Programming by Young-Keun Kim - Handong Global University

Name	        : HWANG MooYeol
ID		        : 22000814
Created         : 07-03-2019

Language/ver    : C /  MSVS2017
Course          : Numerical Programming 2022
Description     : Assignment of Non-linear solver
/------------------------------------------------------------------------------------------*/



#include "stdio.h"
#include "stdlib.h"
#include <math.h>

#include "../../include/myNP_22000814.h"



double func(double x);
double dfunc(double x);

void main() {

	
	/*==========================================================================*/
	/*               Assignment -     Newton Rhapson                            */
	/*==========================================================================*/
	
	/************      Variables declaration & initialization      ************/
	double sol_nr;
	double x0 = 3;
	double tol = 0.0000005;

	printf("------------------------------------------------------------------------------------\n");
	printf("         Newton-Raphson Method Results             \n");
	printf("------------------------------------------------------------------------------------\n");

	/************      Solve  &		Show Output			           ************/
	printf("Newton-Raphson Method Result:\n");
	sol_nr = newtonRaphson(func, dfunc, x0, tol);

	printf("Final Solution: %f \t", sol_nr);
	printf("\n");


	system("pause");
}




/*==========================================================================*/
/*						Function Definitions								*/			
/*==========================================================================*/


double func(const double _x) {
	double g = 9.8;
	double v = 17;
	double x = 20;
	double y = 2;

	return x * tan(_x * PI / 180) - (g * x * x) / (2 * v * v * pow(cos(_x * PI / 180), 2)) - y;
}

double dfunc(const double _x) {
	double g = 9.8;
	double v = 17;
	double x = 20;

	return (x * (1 / pow(cos(_x * PI / 180), 2)) * (PI / 180.0)) + ((g * x * x) / (v * v) * (sin(_x * PI / 180) / pow(cos(_x * PI / 180), 3)) * (PI / 180.0));
}

