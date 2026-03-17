#define ASGN		5		// enter your assignment number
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
	Matrix vecd_Q1 = createMat(vecb_Q1.rows, vecb_Q1.cols);
	Matrix vecx_Q1 = createMat(vecd_Q1.rows, vecd_Q1.cols);

	printMat(matA_Q1, "matA_Q1");
	printMat(vecb_Q1, "vecb_Q1");

	gaussElim(matA_Q1, vecb_Q1, matU_Q1, vecd_Q1);
	backsub(matU_Q1, vecd_Q1, vecx_Q1);

	printMat(matU_Q1, "matU_Q1");
	printMat(vecd_Q1, "vecD_Q1");
	printMat(vecx_Q1, "vecx_Q1");

	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/
	freeMat(matA_Q1);		freeMat(vecb_Q1);
	freeMat(vecd_Q1);		freeMat(matU_Q1);
	freeMat(vecx_Q1);


	/*==========================================================================*/
	/*   Question 2 -  They are in the equilibrium states, and u1,u2, u3 are the relative displacement for each mass. */
	/*==========================================================================*/
	printf("---------------------------------------Question 2---------------------------------------\n");

	Matrix matA_Q2 = txt2Mat(path, "prob2_matK");
	Matrix vecb_Q2 = txt2Mat(path, "prob2_vecf");
	Matrix matU_Q2 = createMat(matA_Q2.rows, matA_Q2.cols);
	Matrix vecd_Q2 = createMat(vecb_Q2.rows, vecb_Q2.cols);
	Matrix vecx_Q2 = createMat(vecd_Q2.rows, vecd_Q2.cols);

	printMat(matA_Q2, "matA_Q2");
	printMat(vecb_Q2, "vecb_Q2");

	gaussElim(matA_Q2, vecb_Q2, matU_Q2, vecd_Q2);
	backsub(matU_Q2, vecd_Q2, vecx_Q2);

	printMat(matU_Q2, "matU_Q2");
	printMat(vecd_Q2, "vecD_Q2");
	printMat(vecx_Q2, "vecx_Q2");

	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/
	freeMat(matA_Q2);		freeMat(vecb_Q2);
	freeMat(vecd_Q2);		freeMat(matU_Q2);
	freeMat(vecx_Q2);

	/*
	printf("---------------------------------------extra---------------------------------------\n");

	Matrix matA_pr = txt2Mat(path, "extra_mat");
	Matrix matP_pr = eye(matA_pr.rows, matA_pr.cols);
	Matrix matU_pr = createMat(matA_pr.rows, matA_pr.cols);
	Matrix matL_pr = createMat(matA_pr.rows, matA_pr.cols);
	Matrix vecb_pr = txt2Mat(path, "practice_vec");
	Matrix vecd_pr = createMat(vecb_pr.rows, vecb_pr.cols);
	Matrix vecx_pr = createMat(vecd_pr.rows, vecd_pr.cols);

	printMat(matA_pr, "matA_pr");
	printMat(vecb_pr, "vecb_pr");

	//gaussElim_PLU(matA_pr, vecb_pr, matL_pr, matU_pr, vecd_pr, matP_pr);
	//solve_PLU(matL_pr, matU_pr, vecd_pr, vecx_pr);

	printMat(matP_pr, "matP_pr");
	printMat(matL_pr, "matL_pr");
	printMat(matU_pr, "matU_pr");
	printMat(vecd_pr, "vecd_pr");
	printMat(vecx_pr, "vecx_pr");
	*/

	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/

	/*
	freeMat(matA_pr);		freeMat(vecb_pr);
	freeMat(vecd_pr);		freeMat(matU_pr);
	freeMat(matP_pr);		freeMat(matL_pr);
	*/


	// free other  created  matrices

	system("pause");
	return 0;
}
