/*----------------------------------------------------------------\
@ Numerical Programming by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol
Created          : 26-03-2018
Modified         : 14-10-2024
Language/ver     : C++ in MSVS2019

Description      : myMatrix.cpp
----------------------------------------------------------------*/

#include "myMatrixQuiz_22000814.h"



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