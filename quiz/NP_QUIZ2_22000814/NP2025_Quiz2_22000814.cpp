/*----------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol 
Created          : 11-11-2025

Description      : Quiz 2 2025
----------------------------------------------------------------*/

#include "myMatrix_Quiz.h"
// DO NOT Include your library "myNP.h"

void LUdecomp(Matrix A, Matrix& L, Matrix& U);
Matrix fwdsub(Matrix L, Matrix b);
Matrix backsub(Matrix U, Matrix y);
Matrix solveLinear(Matrix A, Matrix b);
Matrix invMatrix(Matrix A);

int main(int argc, char* argv[])
{
    //std::string path = "./";
	/*==========================================================================*/
	/*						    Question 1. 									*/
	/*==========================================================================*/

	printf("\n**************************************************");
	printf("\n|                   Question 1.                  |");
	printf("\n**************************************************\n");
    
    
	/************      Variables declaration & initialization      ************/
    double arrayA[9] = { 75, -20, 0.0, -20, 35, -15, 0, -15, 15 };
    double arrayb[3] = { 19.62, 29.43, 14.715 };
    Matrix matrixA = arr2Mat(arrayA, 3, 3);
    Matrix vectorb = arr2Mat(arrayb, 3, 1);
    

    
	/************      Solve  &		Show Output			           ************/
    Matrix vectorx = solveLinear(matrixA, vectorb);
    
    printMat(matrixA, "matrix A");
    printMat(vectorb, "vector b");
    printMat(vectorx, "vector x");

    
    /*==========================================================================*/
    /*						    Question 2. 									*/
    /*==========================================================================*/

    printf("\n**************************************************");
    printf("\n|                 Question 2.						 ");
    printf("\n**************************************************\n");

    
    /************      Solve  &		Show Output			           ************/
    Matrix matrixAinv = invMatrix(matrixA);
    printMat(matrixAinv, "matrix inverse A");

    freeMat(matrixA);
    freeMat(vectorb);
    freeMat(vectorx);
    freeMat(matrixAinv);

	system("pause");
	return 0;
}


/*==========================================================================*/
/*						Function Definitions	MODIFY HERE  				*/
/*==========================================================================*/


void LUdecomp(Matrix A, Matrix& L, Matrix& U) {
    // [TO-DO] Add your code here
    // [TO-DO] Add your code here  
    // [TO-DO] Add your code here
    // [TO-DO] Add your code here
    double mult = 0;


    L = eye(A.rows, A.cols);
    U = copyMat(A);

    for (int k = 0; k < A.rows - 1; ++k) {
        for (int i = k + 1; i < A.cols; ++i) {
            double mult = U.at[i][k] / U.at[k][k];
            L.at[i][k] = mult;                       //update U
            for (int j = k; j < A.rows; ++j)
                U.at[i][j] -= mult * U.at[k][j];     //update L
        }
    }
}


Matrix fwdsub(Matrix L, Matrix b) {
    Matrix	y= createMat(L.rows, 1);
    
    // [TO-DO] Add your code here
    // [TO-DO] Add your code here
    for (int i = 0; i < L.rows ; i++) {
        double sum = 0;
        for (int j = i + 1; j < L.cols; j++)
            sum += L.at[i][j] * y.at[j][0];
        y.at[i][0] = (b.at[i][0] - sum) / L.at[i][i];
    }
    return y;
}



Matrix backsub(Matrix U, Matrix y) {
    Matrix	x = createMat(U.rows, 1);
    
    // [TO-DO] Add your code here
    // [TO-DO] Add your code here
    for (int i = U.rows - 1; i >= 0; i--) {
        double sum = 0;
        for (int j = i + 1; j < U.cols; j++)
            sum += U.at[i][j] * x.at[j][0];
        x.at[i][0] = (y.at[i][0] - sum) / U.at[i][i];
    }
    return x;
}

Matrix solveLinear(Matrix A, Matrix b) {
    Matrix U = copyMat(A);
    Matrix L = eye(A.rows, A.cols);
    Matrix y = createMat(b.rows, b.cols);
    Matrix x = createMat(b.rows, b.cols);
    
    
    // [TO-DO] Add your code here
    // [TO-DO] Add your code here
    LUdecomp(A, L, U);
    y = fwdsub(L, b);
    x = backsub(U, y);

    return x;
}

Matrix invMatrix(Matrix A) {
    Matrix	Ainv = createMat(A.rows, A.rows);
    Matrix U = copyMat(A);
    Matrix L = eye(A.rows, A.cols);
    // [TO-DO] Add your code here
    // [TO-DO] Add your code here
    if (A.rows != A.cols) {
        printf("\n****************************************************");
        printf("\n  ERROR!!: Matrix A is not a square Matrix 'invMatrix' function");
        printf("\n****************************************************\n");
        return createMat(0, 0);
    }

    LUdecomp(A, L, U);

    for (int i = 0; i < U.rows; i++)
        for (int j = 0; j < U.cols; j++)
            if (U.at[i][j] == 0) {
                printf("\n****************************************************");
                printf("\n  U diagonal terms has ZERO");
                printf("\n****************************************************\n");
                return createMat(0, 0);
            }
    




    return Ainv;
}
