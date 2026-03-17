/*----------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author           : YKKIM
Created          : 11-11-2025

Description      : Quiz 2 2025 Header File
----------------------------------------------------------------*/

#include "myMatrix_Quiz.h"

// Free a memory allocated matrix
void freeMat(Matrix _A) {
    // 1. Free allocated column memory
    for (int i = 0; i < _A.rows; i++)
        free(_A.at[i]);
    // 2. Free allocated row memory
    free(_A.at);
}

// Create a matrix from 1D-array
Matrix arr2Mat(double* _1Darray, int _rows, int _cols) {
    Matrix Output = createMat(_rows, _cols);

    for (int i = 0; i < _rows; i++)
        for (int j = 0; j < _cols; j++)
            Output.at[i][j] = _1Darray[i * _cols + j];

    return Output;
}

// Create Matrix with specified size
Matrix createMat(int _rows, int _cols) {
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
void initMat(Matrix _A, double _val) {
    for (int i = 0; i < _A.rows; i++)
        for (int j = 0; j < _A.cols; j++)
            _A.at[i][j] = _val;
}

// Print matrix
void printMat(Matrix _A, const char* _name) {
    printf("%s =\n", _name);
    for (int i = 0; i < _A.rows; i++) {
        for (int j = 0; j < _A.cols; j++)
            printf("%15.4f\t", _A.at[i][j]);
        printf("\n");
    }
    printf("\n");
}

Matrix zeros(int _rows, int _cols) {
    Matrix Out = createMat(_rows, _cols);
    for (int i = 0; i < _rows; i++)
        for (int j = 0; j < _cols; j++)
            Out.at[i][j] = 0;

    return Out;
}

Matrix eye(int _rows, int _cols) {
    if (_rows != _cols) {
        printf("\n****************************************************");
        printf("\n  ERROR!!: dimension error at 'eye' function");
        printf("\n****************************************************\n");
        return createMat(0, 0);
    }
    Matrix Out = createMat(_rows, _cols);
    for (int i = 0; i < _rows; i++) Out.at[i][i] = 1;

    return Out;
}

// Copy matrix
Matrix copyMat(Matrix _A) {
    Matrix Out = createMat(_A.rows, _A.cols);

    // for (int i = 0; i < _A.rows; i++)
    //	for (int j = 0; j < _A.cols; j++)
    //		Out.at[i][j] = _A.at[i][j];

    for (int i = 0; i < _A.rows; i++)
        memcpy(Out.at[i], _A.at[i], sizeof(double) * _A.cols);

    return Out;
}