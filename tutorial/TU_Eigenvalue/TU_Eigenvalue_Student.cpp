/*------------------------------------------------------------------------------------------\
@ Numerical Programming  by Young-Keun Kim - Handong Global University

Author          : Young-Keun Kim
Created         : Jan-04-2019
Modified        : Oct-30-2025
Language/ver	: C in MSVS2017
Course			: Numerical Programming

Description     : Tutorial:  Eigenvalue,Eigenvector
------------------------------------------------------------------------------------------*/

#define ASGN	7		// enter your assignment number
#define EVAL	0		// set 0

// [ MODIFY Path and name of Headerfiles]
#include "../../include/myMatrix_22000814.h"
#include "../../include/myNP_22000814.h"


// [ TUTORIAL:  CREATE FUNCTIONS ]
// These must be in myMatrix.h, myMatrix.cpp
Matrix eigval_student(Matrix A);
void QRdecomp_student(Matrix _A, Matrix* _Q, Matrix* _R);
Matrix eigvec_student(Matrix A);

int main(int argc, char* argv[])
{
#if _WIN64 | _WIN32
	/*	 [¢®¨ª DO NOT EDIT !!!]   Resources file path setting for evaluation	*/
	std::string path = "../../NP_Data/Assignment" + std::to_string(ASGN) + "/";
#elif __APPLE__
	//std::string path = "~/NP_Data/Assignment" + std::to_string(ASGN) + "/";
	std::string path = "../../NP_Data/Assignment" + std::to_string(ASGN) + "/";
#endif
#if EVAL
	path += "eval/";
#endif

	/*==========================================================================*/
	/*					Variables declaration & initialization					*/
	/*--------------------------------------------------------------------------*/
	/*   - You can change the variable names									*/
	/*   - However, you must use the specified file name						*/
	/*		   : For each assignment, the file name will be notified			*/
	/*==========================================================================*/

	// Create a matrix from a 1D-array
	// Matrix matA_Q1 = txt2Mat(path, "prob1_matA");
	double arrayQ1[9] = { 45,30, -25, 30, -24, 68, -25, 68, 80 };

	int N = 3;
	Matrix	matA_Q1 = arr2Mat(arrayQ1, N, N); // NxN
	printMat(matA_Q1, "matA_Q1");

	Matrix eigVals_Q1 = createMat(N, 1);	// Nx1
	Matrix eigVecs_Q1 = createMat(N, N);	// NxN


	/*==========================================================================*/
	/*					Apply your numerical method algorithm					*/
	/*==========================================================================*/

	// [Eigenval/vectors for Q1]
	eigVals_Q1 = eigval_student(matA_Q1);
	eigVecs_Q1 = eigvec_student(matA_Q1);


	/*==========================================================================*/
	/*							  Print your results							*/
	/*==========================================================================*/

	printf("----------------------------------------------------------------------------------------------\n");
	printf("			       Eigenvalue & Eigenvector Results					\n");
	printf("----------------------------------------------------------------------------------------------\n");
	printf("\n[Eigen value]\n\n");
	printMat(eigVals_Q1, "Eigenvalue Q1");
	printf("\n[Eigen vector]\n\n");
	printMat(eigVecs_Q1, "Eigenvector Q1");
	printf("\n\n");


	/*==========================================================================*/
	/*							  Deallocate memory 							*/
	/*==========================================================================*/

	// [Deallocate for Q1]
	freeMat(matA_Q1);
	freeMat(eigVals_Q1);
	freeMat(eigVecs_Q1);

	system("pause");
	return 0;
}



/*==========================================================================*/
/*							 User defined functions						*/
/*==========================================================================*/

// Create eigenvalue matrix:  Nx1
Matrix eigval_student(Matrix _A) {
	int N = _A.rows;
	Matrix Q = createMat(N, N);
	Matrix R = createMat(N, N);
	Matrix U = copyMat(_A);
	Matrix eigOut = zeros(N, 1);
	Matrix lamdas = zeros(N, N);
	int itrMax = 200;

	// (OPTION) Check for Error	:  Dimension of A should be square 
	//							:  Should be  _A.rows==_A.cols  
	if (_A.cols != _A.rows ) {
	//				Display Error Message 
	//				Exit Function
	//				[YOUR CODE GOES HERE]
		printf("\n*************************************************");
		printf("\n  ERROR!!: dimension error at 'multMat' function");
		printf("\n*************************************************\n");
		return createMat(0, 0);
	}

	for (int i = 0; i < itrMax; i++) {
		// Step 1: A = QR decomposition
		// [Q, R] = QRdecomp_student(U); 
		// [YOUR CODE GOES HERE]
		QRdecomp_student(U,&Q,&R);
		// Step 2: Create Similar Matrix A = Q'AQ
		// U = R * Q;
		// [YOUR CODE GOES HERE]
		U = multMat(R, Q);
		
		// (OPTION) You can add an exit condition
		//	Exit this loop if it is near triangular
		//  [YOUR CODE GOES HERE]
	}

	// Step 3: eigenvalues from U
	// lamdas = diag(U);
	//  [YOUR CODE GOES HERE]
	for (int i = 0; i < U.rows; i++)
		for (int j = 0; j < U.cols; j++)
			if (i == j) 
				eigOut.at[i][0] = U.at[i][j];
	
	return eigOut;
}

// QR Factorization using HouseHold Matrix
// Input:	A(nxn)
// Output:	Q(nxn), R(nxn)
void QRdecomp_student(Matrix _A, Matrix* _Q, Matrix* _R)
{
	int N = _A.rows;
	Matrix I = eye(N, N);
	Matrix c = zeros(N, 1);
	Matrix e = zeros(N, 1);
	Matrix v = zeros(N, 1);
	Matrix H = zeros(N, N);

	// Local R, Q
	Matrix R = copyMat(_A);
	Matrix Q = copyMat(I);

	for (int j = 0; j < N - 1; j++) {

		// ÃÊ±âÈ­
		initMat(c, 0.0);
		initMat(e, 0.0);
		initMat(v, 0.0);

		//  Step 1. Create vector[c]
		//  [YOUR CODE GOES HERE]
		for (int i = 0; i < N; i++) {
			c.at[i][0] = R.at[i][j];
		}                              //c = R(:, j);
		for (int i = 0; i < j; i++) {
			c.at[i][0] = 0;
		}                              //c(1:j-1) = 0;
		

		//	Step 2. Create vector[e]
		//  [YOUR CODE GOES HERE]
		if (c.at[j][0] > 0)
			e.at[j][0] = 1;
		else
			e.at[j][0] = -1;

		//	Step 3. Create vector[v]
		//  [YOUR CODE GOES HERE]
		double norm_c = 0.0;

		// norm(c)
		for (int i = 0; i < N; i++)
			norm_c += c.at[i][0] * c.at[i][0];

		norm_c = sqrt(norm_c);

		// v = c + norm(c) * e
		for (int i = 0; i < N; i++)
			v.at[i][0] = c.at[i][0] + norm_c * e.at[i][0];

		//	Step 4. Create matrix[H]
		//  [YOUR CODE GOES HERE]
		//H = I - 2/(v.'*v) * (v*v.');
		Matrix s = multMat(transpose(v), v);
		double scalar = 2.0 / s.at[0][0];

		H = subMat(I, smultMat(multMat(v, transpose(v)) ,scalar));
		
		//	Step 5. Update[Q], [R]
		//  [YOUR CODE GOES HERE]
		//Q = Q*H; R = H * R;
		Q = multMat(Q, H);
		R = multMat(H, R);

	}

	// Copy temporary R,Q to returning _R, _Q
	*_R = copyMat(R);
	*_Q = copyMat(Q);

	// Free R, Q
	freeMat(R);
	freeMat(Q);
}


Matrix eigvec_student(Matrix A) {
	Matrix V = zeros(A.rows - 1, 1);
	Matrix I = eye(A.rows, A.cols);
	Matrix lamda = zeros(1, A.cols);
	Matrix B = zeros(A.rows, A.cols);
	Matrix subB = zeros(A.rows - 1, A.cols - 1);
	Matrix vecB = zeros(A.rows - 1, 1);
	Matrix eigenVec = eye(A.rows, A.cols);
	double normv = 0;
	int i, j, k;
	//  [YOUR CODE GOES HERE]
	//  [YOUR CODE GOES HERE]
	
	if (A.rows != A.cols || (A.rows != 2 && A.rows != 3)) {
		printf("[eigvec] ERROR: A must be 2x2 or 3x3 square\n");
		return createMat(0, 0);
	}
	for (k = 0; k < A.cols; k++) {
		lamda = eigval_student(A);											// Initiallization
		Matrix invsubB = zeros(A.rows - 1, A.cols - 1);
		double x = 0;

		B = subMat(A, smultMat(I, lamda.at[0][k]));

		if (k == 0) {											// V1
			for (i = 0; i < subB.rows; i++) {					// subB 1
				for (j = 0; j < subB.cols; j++) {
					subB.at[i][j] = B.at[i + 1][j + 1];
				}
			}
			for (i = 0; i < vecB.rows; i++) {
				vecB.at[i][0] = -B.at[i + 1][k];				// vecB 1
			}
			invMat(subB, invsubB);
			V = multMat(invsubB, vecB);					// v1 = inv(subB)*vecB
			for (i = 0; i < V.rows; i++) {
				eigenVec.at[i + 1][k] = V.at[i][k];				// V1 to eigenVec
			}
			for (i = 0; i < V.rows; i++) {
				x += pow(V.at[i][0], 2);
			}
			x += pow(1, 2);
			normv = sqrt(x);									// |v1|
			if (normv == 0) {
				printf("ERROR: There is division by 0");
				system("pause");
			}
			for (i = 0; i < eigenVec.rows; i++) {
				eigenVec.at[i][k] = eigenVec.at[i][k] / normv;	// normalization
			}
		}
		else if (k > A.cols - A.cols && k < A.cols - 1) {		          // V2
			subB.at[0][0] = B.at[0][0];							// subB 2
			subB.at[0][1] = B.at[0][2];
			subB.at[1][0] = B.at[2][0];
			subB.at[1][1] = B.at[2][2];
			vecB.at[0][0] = -B.at[0][1];						// vecB 2
			vecB.at[1][0] = -B.at[2][1];
			invMat(subB, invsubB);
			V = multMat(invsubB, vecB);				// v2 = inv(subB)*vecB
			eigenVec.at[0][1] = V.at[0][0];
			eigenVec.at[2][1] = V.at[1][0];						// V2 to eigenVec
			for (i = 0; i < V.rows; i++) {
				x += pow(V.at[i][0], 2);
			}
			x += pow(1, 2);										// |v2|
			normv = sqrt(x);
			if (normv == 0) {
				printf("ERROR: There is division by 0");
				system("pause");
			}
			for (i = 0; i < eigenVec.rows; i++) {
				eigenVec.at[i][k] = eigenVec.at[i][k] / normv;	// normalization
			}
		}
		else if (k >= A.cols - 1) {								// V3
			for (i = 0; i < subB.rows; i++) {					// subB 3
				for (j = 0; j < subB.cols; j++) {
					subB.at[i][j] = B.at[i][j];
				}
			}
			for (i = 0; i < vecB.rows; i++) {
				vecB.at[i][0] = -B.at[i][k];					// vecB 3
			}
			invMat(subB, invsubB);
			V = multMat(invsubB, vecB);				// v3 = inv(subB)*vecB
			for (i = 0; i < V.rows; i++) {
				eigenVec.at[i][k] = V.at[i][0];				    // V3 to eigenVec
			}
			for (i = 0; i < V.rows; i++) {
				x += pow(V.at[i][0], 2);
			}
			x += pow(1, 2);
			normv = sqrt(x);									// |v3|
			if (normv == 0) {
				printf("ERROR: There is division by 0");
				system("pause");
			}
			for (i = 0; i < eigenVec.rows; i++) {
				eigenVec.at[i][k] = eigenVec.at[i][k] / normv;	// normalization
			}
		}
	}

	return eigenVec;
}

void eig(Matrix A, Matrix& V, Matrix& D) {

	Matrix vals = eigval_student(A); 
	Matrix vecs = eigvec_student(A);  

	int N = vals.rows;
	D = zeros(N, N);
	V = zeros(N, N);

	for (int i = 0; i < N - 1; i++) {
		for (int j = i + 1; j < N; j++) {
			if (vals.at[j][0] > vals.at[i][0]) {
				double tmp = vals.at[i][0];
				vals.at[i][0] = vals.at[j][0];
				vals.at[j][0] = tmp;

				for (int r = 0; r < N; r++) {
					double t = vecs.at[r][i];
					vecs.at[r][i] = vecs.at[r][j];
					vecs.at[r][j] = t;
				}
			}
		}
	}

	for (int i = 0; i < N; i++)
		D.at[i][i] = vals.at[i][0];

	V = copyMat(vecs);

	freeMat(vals);
	freeMat(vecs);
}