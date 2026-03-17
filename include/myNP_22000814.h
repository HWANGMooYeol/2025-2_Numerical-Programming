/*----------------------------------------------------------------\
@ Numerical Methods by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol
Created          : 25-07-2025
Modified         : 25-07-2021
Language/ver     : C in MSVS2019

Description      : myNP_tutorial.h
/----------------------------------------------------------------*/

#ifndef		_MY_NM_H		// use either (#pragma once) or  (#ifndef ...#endif)
#define		_MY_NM_H
#define		PI		3.14159265358979323846264338327950288419716939937510582

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void printVec(double* vec, int row);

// Factorial function
extern double factorial(int N);
// Power function
extern double power(double _x, int N);

// Taylor
	// Taylor series approximation for sin(x) using pre-defined functions (input unit: [rad])
extern double sinTaylor(double _x);
	// Taylor series approximation for sin(x) using pre-defined functions (input unit: [deg])
extern double sindTaylor(double _x);

extern double cosTaylor(double _x);

extern double expTaylor(double _x);

//nonlinear
extern double bisection(double func(double x), float _a0, float _b0, float _tol);

extern double newtonRaphson(double func(double x), double dfunc(double x), double _x0, double _tol);

//differentiation
extern void gradient1D(double _x[], double _y[], double dydx[], int m);

extern void gradientFunc(double func(const double x), double _x[], double dydx[], int m);

extern void gradient2DFunc(double x[], double func(const double x), double dy2dx2[], int m);

extern void acceleration(double x[], double y[], double dy2dx2[], int m);

//Integration
extern double simpson13(double x[], double y[], int m);

extern double simpson38(double x[], double y[], int m);

extern double integral(double func(const double x), double a, double b, int n);

//ODE
// 1st order ODE
extern void odeEU(double y[], double odeFunc(const double t, const double y), const double t0, const double tf, const double h, const double y_init);
extern void odeRK2(double y[], double odeFunc(const double t, const double y), const double t0, const double tf, const double h, const double y_init);
extern void odeRK3(double y[], double odeFunc(const double t, const double y), const double t0, const double tf, const double h, const double y0);

// 2nd order ODE
extern void sys2RK2(double y1[], double y2[], void odeFuncSys(double dYdt[], const double t, const double Y[]), const double t0, const double tf, const double h, const double y1_init, const double y2_init);

//linear regression & curve fitting
// Calculates coefficients of least squares regression - Line
extern void linearRegression(double z_opt[], double xdata[], double ydata[], int dataN);

// [COMMENT GOES HERE]
extern void expRegression(double z_opt[], double xdata[], double ydata[], int dataN);

#ifdef __cplusplus
}
#endif

#endif
