/*----------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol 
Created          : 10-17-2025
Modified         : 10-17-2025
Language/ver     : C++ in MSVS2022

Description      : MidTerm2025 - Part 2 
---------------------------------------------------------------*/

// Include your library "myNP.h"
#include "stdio.h"
#include "stdlib.h"
#include <math.h>
#include "../../include/myNP_22000814.h"  // Need to change the path


double func_Q1(double x);
double func_Q2(double x);
double func_Q3(double x);
double dfunc_Q3(double x);

double d2func_Q3(double x);



int main(int argc, char* argv[])
{
	printf("\n**************************************************");
	printf("\n|                 Question 1.		               ");
	printf("\n**************************************************\n");

		
	double ansQ1 = 0.0;
	
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	ansQ1 = 0.5 * integral(func_Q1, -1, 1, 13);

	printf("\n Answer of Q1 = %f \n\n", ansQ1);

	
	
	
	printf("\n**************************************************");
	printf("\n|                 Question 2.						 ");
	printf("\n**************************************************\n");

	double ansQ2=0;
	int m = 21;

	double dy2dx2[21] = { 0 };

	double x[21] = { 0 };
	for (int i = 1; i < m; i++)
		x[i] = x[i - 1] + 1;

	gradient2DFunc(x, func_Q2, dy2dx2, m);
	ansQ2 = dy2dx2[1];
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here


	printf("\n Answer of Q2 = %0.4f \n\n", ansQ2);
	



	printf("\n**************************************************");
	printf("\n|                 Question 3					    ");
	printf("\n**************************************************\n");

	
	double ansQ3_x = 0;
	double ansQ3_y = 0;
	double tol = 0.00001;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	ansQ3_x = newtonRaphson(dfunc_Q3, d2func_Q3, 1, tol);
	ansQ3_y = func_Q3(ansQ3_x);

	printf("\n Answer of Q3 x= %0.4f \t y= %0.4f \n\n", ansQ3_x, ansQ3_y);
	
	

	system("pause");
	return 0;
}



/*==========================================================================*/
/*						Function Definitions								*/
/*==========================================================================*/

double func_Q1(double x)
{
	double out = 0.0;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	out = 4 / (1 + pow(x, 2));

	return out;
}

double func_Q2(double x)
{
	double out = 0.0;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	out = (1 / (sqrt(2 * PI) * 3)) * exp(-pow(x, 2) / (2 * 9));

	return out;
}

double func_Q3(double x)
{
	double out = 0.0;
	double L = 3;
	double E = 70;
	double I = 52.9 * pow(10, -6);
	double w = 15;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	out = (-w / (120 * L * E * I)) * ((-pow(L, 4) * x) + 2 * pow(L, 2) * pow(x, 3) - pow(x, 5));

	return out;
}

double dfunc_Q3(double x)
{
	double out = 0.0;
	double L = 3;
	double E = 70;
	double I = 52.9 * pow(10, -6);
	double w = 15;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	out = (-w / (120 * L * E * I)) * ((-pow(L, 4)) + 6 * pow(L, 2) * pow(x, 2) - 5*pow(x, 4));

	return out;
}

double d2func_Q3(double x)
{
	double out = 0.0;
	double L = 3;
	double E = 70;
	double I = 52.9 * pow(10, -6);
	double w = 15;

	// [TO-DO] Add your code here
	// [TO-DO] Add your code here
	out = (-w / (120 * L * E * I)) * ( 12 * pow(L, 2) * x - 20 * pow(x, 3));

	return out;
}


