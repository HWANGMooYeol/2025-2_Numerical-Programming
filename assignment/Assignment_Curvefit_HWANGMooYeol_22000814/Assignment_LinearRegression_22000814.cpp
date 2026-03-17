/*------------------------------------------------------------------------------------------\
@ Numerical Programming  by Young-Keun Kim - Handong Global University

Author          : HWANGMooYeol
Created         : Jan-04-2019
Modified        : 2025.11.28
Language/ver	: C in MSVS2017
Course			: Numerical Programming

Description     : Assignment 9 Linear Regression
/------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*/
/*			MODIFY Path and name of Headerfiles										 		*/
/*------------------------------------------------------------------------------------------*/
#include "../../include/myNP_22000814.h"
#include "../../include/myMatrix_22000814.h"


int main(int argc, char* argv[])
{
/*------------------------------------------------------------------------------------------*/
	/*==========================================================================*/
	/*					Part 1-1:  Linear Regression (line)						*/
	/*--------------------------------------------------------------------------*/
	/*   - order n=1 linearFit													*/
	/*==========================================================================*/


	/*==========================================================================*/
	/*						Initialization										*/
	/*==========================================================================*/

	// Initial Conditions
	double L[] = { 1,     2,     3,     4,     5,     6,     7,     8,     9,    10 };
	double V[] = {3.7897,    6.3118,    9.2534,   10.6665,   13.0796,   15.6108,   18.5669,   21.0461,   23.3253,   25.4691 };
	double Z_Q1[2] = { 0 };
	double vout = 0;
	int orderN = 1;	// nth order	
	int m_Q1 = 10;	// length of dataset 
	
	// Check Is length(X)~= length(Y) ? Exit: Continue 
	int mx = sizeof(L) / sizeof(L[0]);
	int my = sizeof(V) / sizeof(V[0]);
	if (my != mx) {
		printf("[ERROR] X and Y have different length!! \n\r");
		return 0;
	}

	/*==========================================================================*/
	/*					Apply your numerical algorithm							*/
	/*==========================================================================*/

	// [YOUR CODE GOES HERE]
	// [YOUR CODE GOES HERE]
	linearRegression(Z_Q1, L, V, m_Q1);
	vout = Z_Q1[0] + Z_Q1[1] * 11;
			
	printf("----------------------------------------------------------------\n");
	printf("\t\t Part 1: Linear Regression (Line)							\n");
	printf("----------------------------------------------------------------\n");
	printf("Z_Q1= [a0=%.3f, a1=%.3f] \n\n\r", Z_Q1[0], Z_Q1[1]);
	printf("Estimated V(L=11N)= %.3f \n\n\r", vout);

	

/*------------------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------------------*/
	/*==========================================================================*/
	/*					Part 2:  Exponential fit								*/
	/*--------------------------------------------------------------------------*/
	/*   yhat=a0*exp(a1*t)														*/
	/*   																		*/
	/*==========================================================================*/

	/*==========================================================================*/
	/*						Initialization										*/
	/*==========================================================================*/
	// [YOUR CODE GOES HERE]
	double Tdata[] = { 2,   4,   6,   8,   10,  12,  14,  16,  18,  20,  22,  24,  26,   28,   30 };
	double Vdata[] = { 9.7, 8.1, 6.6, 5.1, 4.4, 3.7, 2.8, 2.4, 2.0, 1.6, 1.4, 1.1, 0.85, 0.69, 0.6 };
	double Z_Q2[2] = { 0 };
	double vout2 = 0;
	double C = 0;
	double R = 5*pow(10,6);
	int m_Q2 = 15;	// length of dataset 

	// Check Is length(X)~= length(Y) ? Exit: Continue 
	int mx2 = sizeof(Tdata) / sizeof(Tdata[0]);
	int my2 = sizeof(Vdata) / sizeof(Vdata[0]);
	if (my2 != mx2) {
		printf("[ERROR] X and Y have different length!! \n\r");
		return 0;
	}

	/*==========================================================================*/
	/*					Apply your numerical method algorithm					*/
	/*==========================================================================*/
	// [YOUR CODE GOES HERE]

	expRegression(Z_Q2, Tdata, Vdata, m_Q2);
	vout2 = Z_Q2[0] * exp(Z_Q2[1] * 32);
	C = -(1 / (R * Z_Q2[1]));

	printf("----------------------------------------------------------------\n");
	printf("\t\t Part 2: Exponential Cure-fit							\n");
	printf("----------------------------------------------------------------\n");
	printf("Z_Q2= [a0=%.3f, a1=%.3f] \n\n\r", Z_Q2[0], Z_Q2[1]);
	printf("best parameters of capacitance C=%.7f and initial voltage V0=%.3f \n\n\r", C, Z_Q2[0]);
	printf("Estimated V(t=32)= %.3f \n\n\r", vout2);

	system("pause");
	return 0;
}
