/*----------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author           : YKKIM
Created          : 11-11-2025

Description      : Quiz 2 2025 Header File
----------------------------------------------------------------*/


#ifndef _MY_MATRIX_H  // use either (#pragma once) or  (#ifndef ...#endif)
#define _MY_MATRIX_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

typedef struct {
    double** at;
    int rows, cols;
} Matrix;

void freeMat(Matrix _A);
Matrix arr2Mat(double* _1Darray, int _rows, int _cols);
Matrix createMat(int _rows, int _cols);
void initMat(Matrix _A, double _val);
void printMat(Matrix _A, const char* _name);
Matrix zeros(int _rows, int _cols);
Matrix eye(int _rows, int _cols);
Matrix copyMat(Matrix _A);

#endif