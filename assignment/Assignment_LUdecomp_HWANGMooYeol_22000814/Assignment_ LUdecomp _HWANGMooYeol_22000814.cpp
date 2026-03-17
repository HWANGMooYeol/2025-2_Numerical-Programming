/*-------------------------------------------------------------------------------\
@ Numerical Programming by Y.K. Kim - Handong Global University

Author           : HWANG MooYeol
Created          : 2025.10.30
Language/ver     : C++ in MSVS2019

Description      : Assignment6 LU decomposition and Matrix Inverse
-------------------------------------------------------------------------------*/

#define ASGN		6		// enter your assignment number
#define EVAL		0		// [воик DO NOT EDIT !!!]


#include "../../include/myMatrix_22000814.h"
#include "../../include/myNP_22000814.h"


int main(int argc, char* argv[])
{

	/*	 [воик DO NOT EDIT !!!]   Resources file path setting for evaluation	*/
// #if _WIN64 | _WIN32
// 	std::string path = "C:/NP_Data/Assignment" + std::to_string(ASGN) + "/";

// #elif __APPLE__
// 	std::string path = "~/NP_Data/Assignment" + std::to_string(ASGN) + "/";
// #endif

	std::string path = "../../NP_Data/Assignment" + std::to_string(ASGN) + "/";
#if EVAL
	path += "eval/";
#endif

	/*==========================================================================*/
	/*   Question 1 -    Determine the reactions at the ball joint and tension forces in the following system. */
	/*==========================================================================*/
	printf("---------------------------------------Question 1---------------------------------------\n");

	Matrix matA_Q1 = txt2Mat(path, "prob1_matA");
	Matrix vecb_Q1 = txt2Mat(path, "prob1_vecb");
	Matrix matU_Q1 = createMat(matA_Q1.rows, matA_Q1.cols);
	Matrix matL_Q1 = eye(matA_Q1.rows, matA_Q1.cols);
	Matrix vecx_Q1 = createMat(vecb_Q1.rows, vecb_Q1.cols);

	printMat(matA_Q1, "matA_Q1");
	printMat(vecb_Q1, "vecb_Q1");

	LUdecomp(matA_Q1, matL_Q1, matU_Q1);
	solveLU(matL_Q1, matU_Q1, vecb_Q1, vecx_Q1);

	printMat(matL_Q1, "matL_Q1");
	printMat(matU_Q1, "matU_Q1");
	printMat(vecx_Q1, "vecx_Q1");

	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/
	freeMat(matA_Q1);		freeMat(vecb_Q1);
	freeMat(matU_Q1);
	freeMat(vecx_Q1);		freeMat(matL_Q1);


	/*==========================================================================*/
	/*   Question 2 -  They are in the equilibrium states, and u1,u2, u3 are the relative displacement for each mass. */
	/*==========================================================================*/
	printf("---------------------------------------Question 2---------------------------------------\n");

	Matrix matA_Q2 = txt2Mat(path, "prob2_matK");
	Matrix vecb_Q2 = txt2Mat(path, "prob2_vecf");
	Matrix matU_Q2 = createMat(matA_Q2.rows, matA_Q2.cols);
	Matrix matL_Q2 = eye(matA_Q2.rows, matA_Q2.cols);
	Matrix vecx_Q2 = createMat(vecb_Q2.rows, vecb_Q2.cols);

	printMat(matA_Q2, "matA_Q2");
	printMat(vecb_Q2, "vecb_Q2");

	LUdecomp(matA_Q2, matL_Q2, matU_Q2);
	solveLU(matL_Q2, matU_Q2, vecb_Q2, vecx_Q2);

	printMat(matL_Q2, "matL_Q2");
	printMat(matU_Q2, "matU_Q2");
	
	printMat(vecx_Q2, "vecx_Q2");

	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/
	freeMat(matA_Q2);		freeMat(vecb_Q2);
	freeMat(matU_Q2);
	freeMat(vecx_Q2);		freeMat(matL_Q2);


	/*==========================================================================*/
	/*   Question 3 -  3.	Create a function that finds the inverse of A. */
	/*==========================================================================*/
	printf("---------------------------------------Question 3---------------------------------------\n");

	Matrix mat1 = txt2Mat(path, "prob1_matA");
	Matrix Ainv_Q1 = createMat(0, 0);

	Matrix mat2 = txt2Mat(path, "prob2_matK");
	Matrix Ainv_Q2 = createMat(0, 0);

	invMat(mat1, Ainv_Q1);
	invMat(mat2, Ainv_Q2);

	printMat(mat1, "A_Q1");
	printMat(Ainv_Q1, "Ainv_Q1");
	printMat(mat2, "A_Q2");
	printMat(Ainv_Q2, "Ainv_Q2");

	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/
	freeMat(mat1);		freeMat(Ainv_Q1);
	freeMat(mat2);		freeMat(Ainv_Q2);




	// free other  created  matrices

	system("pause");
	return 0;
}
