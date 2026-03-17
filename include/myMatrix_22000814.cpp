/*----------------------------------------------------------------\
@ Numerical Programming by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol
Created          : 26-03-2018
Modified         : 14-10-2024
Language/ver     : C++ in MSVS2019

Description      : myMatrix.cpp
----------------------------------------------------------------*/

#include "myMatrix_22000814.h"



// Free a memory allocated matrix
void	freeMat(Matrix _A)
{
	// 1. Free allocated column memory
	for (int i = 0; i < _A.rows; i++)
		free(_A.at[i]);
	// 2. Free allocated row memory
	free(_A.at);
}

// Create a matrix from a text file
Matrix	txt2Mat(std::string _filePath, std::string _fileName)
{
	std::ifstream file;
	std::string temp_string, objFile = _filePath + _fileName + ".txt";
	int temp_int = 0, nRows = 0;

	file.open(objFile);
	if (!file.is_open()) {
		printf("\n*********************************************");
		printf("\n  Could not access file: 'txt2Mat' function");
		printf("\n*********************************************\n");
		return createMat(0, 0);
	}
	while (getline(file, temp_string, '\t'))
		temp_int++;
	file.close();

	file.open(objFile);
	while (getline(file, temp_string, '\n'))
		nRows++;
	file.close();

	int nCols = (temp_int - 1) / nRows + 1;
	Matrix Out = createMat(nRows, nCols);

	file.open(objFile);
	for (int i = 0; i < nRows; i++)
		for (int j = 0; j < nCols; j++) {
			file >> temp_string;
			Out.at[i][j] = stof(temp_string);
		}
	file.close();

	return Out;
}

// Create Matrix with specified size
Matrix	createMat(int _rows, int _cols)
{
	// check matrix dimension
	if (_rows < 0 || _cols < 0) {
		printf("\n****************************************************");
		printf("\n  ERROR!!: dimension error at 'createMat' function");
		printf("\n****************************************************\n");
		return createMat(0, 0);
	}

	Matrix Out;
	// 1. Allocate row array first
	Out.at = (double**)malloc(sizeof(double*) * _rows);
	// 2. Then, allocate column 
	for (int i = 0; i < _rows; i++)
		Out.at[i] = (double*)malloc(sizeof(double) * _cols);
	// 3. Initialize row & column values of a matrix
	Out.rows = _rows;
	Out.cols = _cols;

	// 4. Initialize with zero (optional)
	initMat(Out, 0);
	return Out;
}


// initialization of Matrix elements
void	initMat(Matrix _A, double _val)
{
	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _A.cols; j++)
			_A.at[i][j] = _val;
}

// Print matrix
void	printMat(Matrix _A, const char* _name)
{
	printf("%s =\n", _name);
	for (int i = 0; i < _A.rows; i++) {
		for (int j = 0; j < _A.cols; j++)
			printf("%15.6f\t", _A.at[i][j]);
		printf("\n");
	}
	printf("\n");
}

// Matrix addition
Matrix	addMat(Matrix _A, Matrix _B)
{
	if (_A.rows != _B.rows || _A.cols != _B.cols) {
		printf("\n*************************************************");
		printf("\n  ERROR!!: dimension error at 'addMat' function");
		printf("\n*************************************************\n");
		return createMat(0, 0);
	}

	Matrix Out = createMat(_A.rows, _B.cols);
	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _B.cols; j++)
			Out.at[i][j] = _A.at[i][j] + _B.at[i][j];

	return Out;
}



// Create a matrix from 1D-array
Matrix	arr2Mat(double* _1Darray, int _rows, int _cols)
{
	Matrix Output = createMat(_rows, _cols);

	for (int i = 0; i < _rows; i++)
		for (int j = 0; j < _cols; j++)
			Output.at[i][j] = _1Darray[i * _cols + j];

	return Output;
}


//////////////////////////////////////////////////////////////////
/*				Tutorial	&  Assignment						*/
//////////////////////////////////////////////////////////////////

// Create matrix of all zeros
extern Matrix	zeros(int _rows, int _cols)
{
	Matrix Out = createMat(_rows, _cols);
	// add your code here
	// add your code here
	// add your code here
	for (int i = 0; i < _rows; i++)
		for (int j = 0; j < _cols; j++)
			Out.at[i][j] = 0;

	return Out;
}


// Create matrix of all zeros
extern Matrix	ones(int _rows, int _cols)
{
	Matrix Out = createMat(_rows, _cols);
	// add your code here
	// add your code here
	// add your code here
	for (int i = 0; i < _rows; i++)
		for (int j = 0; j < _cols; j++)
			Out.at[i][j] = 1;

	return Out;
}


// Create identity matrix
extern Matrix eye(int _rows, int _cols)
{
	Matrix Out = createMat(_rows, _cols);
	// add your code here
	// add your code here
	// add your code here
	for (int i = 0; i < _rows; i++)
		for (int j = 0; j < _cols; j++)
			if (i == j) Out.at[i][j] = 1;

	return Out;
}


// Matrix subtraction
extern	Matrix	subMat(Matrix _A, Matrix _B) {
	Matrix Out = createMat(_A.rows, _A.cols);
	// add your code here
	// add your code here
	// add your code here
	if (_A.rows != _B.rows || _A.cols != _B.cols) {
		printf("\n*************************************************");
		printf("\n  ERROR!!: dimension error at 'subMat' function");
		printf("\n*************************************************\n");
		return createMat(0, 0);
	}

	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _A.cols; j++)
			Out.at[i][j] = _A.at[i][j] - _B.at[i][j];

	return Out;
}


// Multiply  matrix A and matrix B  OUT=AB
extern	Matrix	multMat(Matrix _A, Matrix _B) {
	Matrix Out = createMat(_A.rows, _B.cols);
	// add your code here
	// add your code here
	// add your code here
	if (_A.cols != _B.rows) {
		printf("\n*************************************************");
		printf("\n  ERROR!!: dimension error at 'multMat' function");
		printf("\n*************************************************\n");
		return createMat(0, 0);
	}

	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _B.cols; j++)
			for (int k = 0; k < _A.cols; k++) 
				Out.at[i][j] += _A.at[i][k] * _B.at[k][j];

	return Out;

}


// Multiply  matrix A with a scalar k
extern	Matrix	smultMat(Matrix _A, double _k) {
	Matrix Out = createMat(_A.rows, _A.cols);
	// add your code here
	// add your code here
	// add your code here

	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _A.cols; j++)
			Out.at[i][j] = _A.at[i][j] * _k ;

	return Out;
}


// Create Transpose matrix
extern	Matrix	transpose(Matrix _A) {
	Matrix Out = createMat(_A.cols, _A.rows);
	// add your code here
	// add your code here
	// add your code here
	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _A.cols; j++)
			Out.at[j][i] = _A.at[i][j];

	return Out;
}


// Copy matrix
extern	Matrix	copyMat(Matrix _A) {
	Matrix Out = createMat(_A.rows, _A.cols);
	// add your code here
	// add your code here
	// add your code here
	for (int i = 0; i < _A.rows; i++)
		for (int j = 0; j < _A.cols; j++)
			Out.at[i][j] = _A.at[i][j];

	return Out;

}

//gaussElim without pivoting
void gaussElim(Matrix A, Matrix b, Matrix& U, Matrix& d) {

	U = copyMat(A);
	d = copyMat(b);

	for (int k = 0; k < A.rows - 1; k++) {
		for (int i = k + 1; i < A.rows; i++) {
			double m = U.at[i][k] / U.at[k][k];
			for (int j = k; j < A.cols; j++) {
				U.at[i][j] = U.at[i][j] - m * U.at[k][j];
			}
			d.at[i][0] = d.at[i][0] - m * d.at[k][0];
		}
	}
}

//back substitution
void backsub(Matrix U, Matrix d, Matrix& x) {
	for (int i = U.rows - 1; i >= 0; i--) {
		double sum = 0;
		for (int j = i + 1; j < U.cols; j++) {
			sum += U.at[i][j] * x.at[j][0];
		}
		x.at[i][0] = (d.at[i][0] - sum) / U.at[i][i];
	}
}

//LUdecomp without partial pivoting
void LUdecomp(Matrix A, Matrix& L, Matrix& U) {
	const int n = A.rows;

	L = eye(n, n);
	U = copyMat(A);

	for (int k = 0; k < n - 1; ++k) {
		for (int i = k + 1; i < n; ++i) {
			double m = U.at[i][k] / U.at[k][k];
			L.at[i][k] = m;

			for (int j = k; j < n; ++j) {
				U.at[i][j] -= m * U.at[k][j];
			}
		}
	}
}

//LUdecomp with partial pivoting

//fwd substitution
extern Matrix fwdSub(Matrix L, Matrix b, Matrix y) {


	if (y.rows != L.rows || y.cols != 1) {
		if (y.rows * y.cols) freeMat(y);
		y = createMat(L.rows, 1);
	}
	else {
		initMat(y, 0.0);
	}


	for (int i = 0; i < L.rows; i++) {
		double sum = 0;
		for (int j = 0; j < i; j++) {
			sum += L.at[i][j] * y.at[j][0];
		}
		y.at[i][0] = (b.at[i][0] - sum) / L.at[i][i];
	}
	return y;
}


//solve LU without pivoting
void solveLU(Matrix L, Matrix U, Matrix b, Matrix& x) {
	Matrix y = createMat(0, 0);

	y = fwdSub(L, b, y);
	backsub(U, y, x);

	freeMat(y);
}

//inverse matrix
double invMat(Matrix A, Matrix& Ainv) {

	if (A.rows != A.cols) {
		printf("[invMat] ERROR: not square\n");
		return 0.0;
	}
	const int n = A.rows;

	Matrix L = zeros(n, n);
	Matrix U = zeros(n, n);
	LUdecomp(A, L, U); 

	Matrix I = eye(n, n);
	Matrix x = createMat(n, 1);
	Matrix AI = createMat(n, 1);
	Matrix Uc = zeros(n, n);  
	Matrix Lc = zeros(n, n);   

	
	for (int j = 0; j < n; j++) {
		for (int i = 0; i < n; i++) {
			AI.at[i][0] = I.at[i][j];
		}
		
		backsub(U, AI, x);  

		for (int i = 0; i < n; i++) {
			Uc.at[i][j] = x.at[i][0];
		}
	}

	
	for (int j = 0; j < n; j++) {
		for (int i = 0; i < n; i++) {
			AI.at[i][0] = I.at[i][j];
		}
	
		x = fwdSub(L, AI, x);

		for (int i = 0; i < n; i++) {
			Lc.at[i][j] = x.at[i][0];
		}
	}

	if (Ainv.rows != n || Ainv.cols != n) {
		if (Ainv.rows * Ainv.cols) {
			freeMat(Ainv);
		}
		Ainv = createMat(n, n);
	}
	Matrix tmp = multMat(Uc, Lc);

	for (int i = 0; i < n; ++i)
		for (int j = 0; j < n; ++j)
			Ainv.at[i][j] = tmp.at[i][j];

	// free
	freeMat(tmp); freeMat(L); freeMat(U);
	freeMat(I); freeMat(x); freeMat(AI); freeMat(Uc); freeMat(Lc);

	return 0;
}

//eigen

// Create eigenvalue matrix:  Nx1
Matrix eigval(Matrix _A) {
	int N = _A.rows;
	Matrix Q = createMat(N, N);
	Matrix R = createMat(N, N);
	Matrix U = copyMat(_A);
	Matrix eigOut = zeros(N, 1);
	Matrix lamdas = zeros(N, N);
	int itrMax = 200;

	// (OPTION) Check for Error	:  Dimension of A should be square 
	//							:  Should be  _A.rows==_A.cols  
	if (_A.cols != _A.rows) {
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
		QRdecomp(U, &Q, &R);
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
void QRdecomp(Matrix _A, Matrix* _Q, Matrix* _R)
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

		// 초기화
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

		H = subMat(I, smultMat(multMat(v, transpose(v)), scalar));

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


Matrix eigvec(Matrix A) {
	Matrix V = zeros(A.rows - 1, 1);
	Matrix I = eye(A.rows, A.cols);
	Matrix lamda = zeros(1, A.cols);
	Matrix B = zeros(A.rows, A.cols);
	Matrix subB = zeros(A.rows - 1, A.cols - 1);
	Matrix vecB = zeros(A.rows - 1, 1);
	Matrix eigenVec = zeros(A.rows, A.cols);
	double normv = 0;

	if (A.rows != A.cols || (A.rows != 2 && A.rows != 3)) {
		printf("[eigvec] ERROR: A must be 2x2 or 3x3 square\n");
		return createMat(0, 0);
	}

	const double eps = 1e-12;  // ▶ 아주 작은 수(0 나눗셈 방지)

	lamda = eigval(A);

	for (int k = 0; k < A.cols; k++) {
		B = subMat(A, smultMat(I, lamda.at[0][k]));

		Matrix invsubB = zeros(A.rows - 1, A.cols - 1);
		double x = 0.0;

		if (k == 0) {
			//  V1 
			if (A.rows == 2) {
				double b11 = B.at[1][1];
				if (fabs(b11) > eps) {
					eigenVec.at[0][k] = 1.0;
					eigenVec.at[1][k] = -B.at[1][0] / b11;
				}
				else {
					double b00 = B.at[0][0];
					eigenVec.at[1][k] = 1.0;
					eigenVec.at[0][k] = (fabs(b00) > eps) ? (-B.at[0][1] / b00) : 0.0;
				}
			}
			else {
				// 3x3
				for (int i = 0; i < subB.rows; i++)
					for (int j = 0; j < subB.cols; j++)
						subB.at[i][j] = B.at[i + 1][j + 1];

				for (int i = 0; i < vecB.rows; i++)
					vecB.at[i][0] = -B.at[i + 1][0];

				invMat(subB, invsubB);
				V = multMat(invsubB, vecB);

				eigenVec.at[0][k] = 1.0;
				for (int i = 0; i < V.rows; i++)
					eigenVec.at[i + 1][k] = V.at[i][0];
			}
		}
		else if (k < A.cols - 1) {
			// ------- V2 (3x3)
			if (A.rows == 3) {
				subB.at[0][0] = B.at[0][0];
				subB.at[0][1] = B.at[0][2];
				subB.at[1][0] = B.at[2][0];
				subB.at[1][1] = B.at[2][2];

				vecB.at[0][0] = -B.at[0][1];
				vecB.at[1][0] = -B.at[2][1];

				invMat(subB, invsubB);
				V = multMat(invsubB, vecB);

				eigenVec.at[0][k] = V.at[0][0];
				eigenVec.at[1][k] = 1.0;
				eigenVec.at[2][k] = V.at[1][0];
			}
			else {
				printf("[eigvec] Internal logic error: middle column on 2x2.\n");
				return createMat(0, 0);
			}
		}
		else {
			// ------- Vlast
			if (A.rows == 2) {
				// ▶ 2x2
				double b00 = B.at[0][0];
				if (fabs(b00) > eps) {
			
					eigenVec.at[1][k] = 1.0;
					eigenVec.at[0][k] = -B.at[0][1] / b00;
				}
				else {
		
					double b11 = B.at[1][1];
					eigenVec.at[0][k] = 1.0;
					eigenVec.at[1][k] = (fabs(b11) > eps) ? (-B.at[1][0] / b11) : 0.0;
				}
			}
			else {
				// 3x3
				for (int i = 0; i < subB.rows; i++)
					for (int j = 0; j < subB.cols; j++)
						subB.at[i][j] = B.at[i][j];

				for (int i = 0; i < vecB.rows; i++)
					vecB.at[i][0] = -B.at[i][A.cols - 1];

				invMat(subB, invsubB);
				V = multMat(invsubB, vecB);

				for (int i = 0; i < V.rows; i++)
					eigenVec.at[i][k] = V.at[i][0];
				eigenVec.at[A.rows - 1][k] = 1.0;
			}
		}

		x = 0.0;
		for (int i = 0; i < eigenVec.rows; i++) x += pow(eigenVec.at[i][k], 2);
		normv = sqrt(x);
		if (normv == 0) {
			printf("[eigvec] ERROR: zero-norm eigenvector (possibly defective eigenvalue).\n");
			return createMat(0, 0);
		}
		for (int i = 0; i < eigenVec.rows; i++) eigenVec.at[i][k] /= normv;
	}
	return eigenVec;
}

void eig(Matrix A, Matrix& V, Matrix& D) {

	Matrix vals = eigval(A);
	Matrix vecs = eigvec(A);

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

double norm2(Matrix F) {
	double sum = 0;

	for (int i = 0; i < F.rows; i++) {
		sum += F.at[i][0] * F.at[i][0];
	}

	return sqrt(sum);
}

Matrix nonlinearSys(Matrix Funcs(Matrix _Z), Matrix Jacob(Matrix _Z), Matrix _Z0, double tol) {
	// Initialization
	//int n = _Z0.cols;
	int n = _Z0.rows;
	double loss = 10;
	Matrix J = zeros(n, n);
	Matrix F = zeros(n, 1);
	Matrix H = zeros(n, 1);
	Matrix Z = zeros(n, 1);

	Matrix L = zeros(n, n);
	Matrix U = zeros(n, n);

	// Initial condition
	Z = _Z0;

	for (int k = 0; k < 20; k++) {
		F = Funcs(Z);
		J = Jacob(Z);

		// [TO-DO]  YOUR CODE GOES HERE
		// F =-1*F;
		// F=____________
		F = smultMat(F, -1);

		// [TO-DO]  YOUR CODE GOES HERE
		// Solve for H in  JH = (-F)	
		// H = ___________
		LUdecomp(J, L, U);
		solveLU(L, U, F, H);

		// [TO-DO]  YOUR CODE GOES HERE
		//	Z = Z + H;
		Z = addMat(Z, H);


		// After Z update, print loss
		F = Funcs(Z);

		// [TO-DO]  YOUR CODE GOES HERE
		loss = norm2(F);   // sqrt((F.at[0][0])^2+(F.at[1][0])^2+...)

		printf("iter =%d \t x=%0.3f \t y=%0.3f \t loss=%0.3f\n", k, Z.at[0][0], Z.at[1][0], loss);

		if (loss < tol) {
			printf("Early Termination\n\r");
			return Z;
		}
	}
	return Z;
}
