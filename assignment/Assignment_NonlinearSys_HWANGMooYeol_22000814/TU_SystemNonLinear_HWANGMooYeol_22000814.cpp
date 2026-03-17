/*------------------------------------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author          : HWANG MooYeol
Created         : 01-04-2019
Modified        : 2025. 12. 07
Language/ver	: C in MSVS2017
Course			: Numerical Programming 

Description     : TU System of NonLinear
/------------------------------------------------------------------------------------------*/


#include "stdio.h"
#include "stdlib.h"
#include <math.h>

#include "../../include/myNP_22000814.h"
#include "../../include/myMatrix_22000814.h"


// Defined in main code
Matrix myFuncEx1(Matrix X);
Matrix myJacobEx1(Matrix X);
Matrix myFuncEx2(Matrix X);
Matrix myJacobEx2(Matrix X);





void main() {

	/*==========================================================================*/
	/*					Variables declaration & initialization					*/
	/*--------------------------------------------------------------------------*/
	/*   - You can change the variable names									*/
	/*   - However, you must use the specified file name						*/
	/*	   : For each assignment, the file name will be notified on HISNET		*/
	/*==========================================================================*/

	/************      Variables declaration & initialization      ************/
	double loss = 0;
	double n1 = 2;
	Matrix J1 = zeros(n1, n1);
	Matrix F1 = zeros(n1, 1);
	Matrix H1 = zeros(n1, 1);
	Matrix Z1 = zeros(n1, 1);

	double n2 = 3;
	Matrix J2 = zeros(n2, n1);
	Matrix F2 = zeros(n2, 1);
	Matrix H2 = zeros(n2, 1);
	Matrix Z2 = zeros(n2, 1);

	// Initial condition
	double z1_0[2] = { 2.5, 2 };
	double z2_0[3] = { 25.0/180.0*PI, 90, 90 };

	/*==========================================================================*/
	/*					Apply your numerical method algorithm					*/
	/*==========================================================================*/
	printf("----------------------------------------------------------------------------------------------\n");
	printf("			            System of NonLinear	--------EX1												  \n");
	printf("----------------------------------------------------------------------------------------------\n\r");
	
	Z1 = arr2Mat(z1_0, n1, 1);
	Z1 = nonlinearSys(myFuncEx1, myJacobEx1, Z1, 0.001);
	printMat(Z1, "Z");

	printf("----------------------------------------------------------------------------------------------\n");
	printf("			            System of NonLinear	--------EX2												  \n");
	printf("----------------------------------------------------------------------------------------------\n\r");

	Z2 = arr2Mat(z2_0, n2, 1);
	Z2 = nonlinearSys(myFuncEx2, myJacobEx2, Z2, 0.001);
	printMat(Z2, "Z");



	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/
	freeMat(J1);	freeMat(H1);	freeMat(F1); 	freeMat(Z1);
	freeMat(J2);	freeMat(H2);	freeMat(F2); 	freeMat(Z2);

	system("pause");
}




/*==========================================================================*/
/*						Function Definitions								*/
/*==========================================================================*/

Matrix myFuncEx1(Matrix X)
{
	int n = X.rows;
	Matrix F = zeros(n, 1);
	double x1 = X.at[0][0];
	double x2 = X.at[1][0];

	// [TO-DO] YOUR CODE GOES HERE
	F.at[0][0] =  x2 - 0.5 * (exp(x1 / 2) + exp(-x1 / 2));
	F.at[1][0] = 9 * (x1) * (x1)+25 * x2 * x2 - 225;

	return F;
}


Matrix myJacobEx1(Matrix X)
{
	int n = X.rows;
	Matrix J = zeros(n, n);
	double x1 = X.at[0][0];
	double x2 = X.at[1][0];

	// [TO-DO] YOUR CODE GOES HERE
	J.at[0][0] = (-0.25) * (exp(x1 / 2) - exp(-x1 / 2)) ;
	J.at[0][1] = 1;
	J.at[1][0] = 18 * x1;
	J.at[1][1] = 50 * x2;


	return J;
}

Matrix myFuncEx2(Matrix X) { 
	int n = X.rows;
	Matrix F = zeros(n, 1);
	double th = X.at[0][0];
	double dx = X.at[1][0];
	double dy = X.at[2][0];

	//Initial Positions
	//P0
	double P0x =0, P0y = 100;
	
	//P1
	double P1x = 0, P1y = -100;

	//Final Positions
	//P0
	double P0x_new = 50,  P0y_new = 186.6025;
	
	//P1
	double P1x_new = 150, P1y_new = 13.3975;

	// [TO-DO] YOUR CODE GOES HERE
	F.at[0][0] = dx - P0x_new + P0x * cos(th) - P0y * sin(th) ;
	F.at[1][0] = dy - P0y_new + P0y * cos(th) + P0x * sin(th);
	F.at[2][0] = dx - P1x_new + P1x * cos(th) - P1y * sin(th);

	return F;

}

Matrix myJacobEx2(Matrix X) {
	int n = X.rows;
	Matrix J = zeros(n, n);
	double th = X.at[0][0];
	double dx = X.at[1][0];
	double dy = X.at[2][0];

	double x0 = 0, y0 = 100, x1 = 0, y1 = -100;

	// [TO-DO] YOUR CODE GOES HERE
	J.at[0][0] = -y0 * cos(th) - x0 * sin(th);
	J.at[0][1] = 1;
	J.at[0][2] = 0;

	J.at[1][0] = x0 * cos(th) - y0 * sin(th);
	J.at[1][1] = 0;
	J.at[1][2] = 1;

	J.at[2][0] = -y1 * cos(th) - x1 * sin(th);
	J.at[2][1] = 1;
	J.at[2][2] = 0;

	return J;

}