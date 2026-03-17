/*----------------------------------------------------------------\
@ C-Tutorial by Young-Keun Kim - Handong Global University

Author           : HWANG MooYeol
Created          : 05-03-2021
Modified         : 09-19-2025
Language/ver     : C++ in MSVS2022

Description      : myNP_tutorial.c
/----------------------------------------------------------------*/

#include "myNP_22000814.h"


void printVec(double* vec, int size)
{
	for (int i = 0; i < size; i++)
		printf("Vector[%d] = %.3f \n", i, vec[i]);
	printf("\n");
}


// factorial function
double factorial(int N)
{
	int y = 1;
	for (int k = 2; k <= N; k++)
		y = y * k;

	return y;
}

// power fuction
double power(double x, int N) {
	double y = 1.0;
	for (int i = 1; i <= N; i++) {
		y = y * x;
	} // end for
	return y;
} // end of power function

//  Taylor series approximation for sin(x) (input unit: [rad])
double sinTaylor(double _x)
{
	int N_max = 10;
	double sinN = 0;

	for (int k = 0; k < N_max; k++)
		// [TODO] add your algorithm here
		sinN = sinN + power(-1, k) * power(_x, 2 * k + 1) / factorial(2 * k + 1);
	return sinN;
}


// Taylor series approximation for sin(x) (input unit: [deg])
double sindTaylor(double _x)
{
	double sinDeg = 0;
	// [TODO] add your algorithm here
	sinDeg = sinTaylor(_x * PI / 180);
	return sinDeg;
}

double cosTaylor(double _x)
{
	int N_max = 10;
	double cosN = 0;

	for (int k = 0; k < N_max; k++)
		// [TODO] add your algorithm here
		cosN = cosN + power(-1, k) * power(_x, 2 * k) / factorial(2 * k);
	return cosN;
}

double expTaylor(double _x)
{
	int N_max = 10;
	double expN = 0;

	for (int k = 0; k < N_max; k++)
		// [TODO] add your algorithm here
		expN = expN + power(_x, k) / factorial(k);
	return expN;
}

// nonlinear
double bisection(double func(double x), float _a0, float _b0, float _tol)
{
	// Define Bisection function, assuming (func(a) * func(b) <0 )
	// Initialization
	int k = 0;
	int Nmax = 100;
	float a = _a0;
	float b = _b0;
	float xn = 0;
	float ep = 1000;

	// Bisection 
	while (k<Nmax && ep>_tol) {
		// Update xn as midpoint
		// [TO-DO] YOUR CODE GOES HERE
		xn = (a + b) / 2;

		// Update range a, b
		// [TO-DO] YOUR CODE GOES HERE
		if (func(a) * func(xn) < 0)
			b = xn;
		else if (func(a) * func(xn) > 0)
			a = xn;

		else if (func(a) * func(b) > 0) {
			printf("No solution exists");
			break;
		}
		else if (func(a) * func(b) == 0) {
			printf("Either (1) a=Xtrue or (2) b=Xtrue");
			break;
		}

		// Check tolerance
		// [TO-DO] YOUR CODE GOES HERE
		ep = fabs(func(xn));

		k++;

		if (k == Nmax) {
			printf("Solution did not converge within given iteration");
			break;
		}

		printf("k:%d \t", k);
		printf("Xn(k): %f \t", xn);
		printf("Tol: %.8f\n", ep);
	}

	return xn;
}

double newtonRaphson(double func(double x), double dfunc(double x), double _x0, double _tol)
{
	float xn = _x0;
	float xn1 = 0;
	float ep = 1000;
	int Nmax = 1000;
	int k = 0;
	double h = 0;
	while (k<Nmax && ep>_tol) {
		if (dfunc(xn) == 0)
		{
			printf("[ERROR] dF == 0 !!\n");
			break;
		}
		else
		{
			// get h=f/df @ x(k)
			// [TO-DO] YOUR CODE GOES HERE
			h = -func(xn) / dfunc(xn);

			// update x(k+1)=x(k)+h(k)
			// [TO-DO] YOUR CODE GOES HERE
			xn = xn + h;

			// check tolerance
			// [TO-DO] YOUR CODE GOES HERE
			ep = fabs(func(xn));  // YOUR CODE GOES HERE 

			k++;

			printf("k:%d \t", k);
			printf("X(k): %f \t", xn);
			printf("Tol: %.10f\n", ep);

		}
	}

	return xn;
}


//differntiation
void gradient1D(double _x[], double _y[], double dydx[], int m) {

	double h = _x[1] - _x[0];

	dydx[0] = (-3 * _y[0] + 4 * _y[1] - _y[2]) / (2 * h);

	for (int i = 1; i < m - 1; i++) {

		dydx[i] = (_y[i + 1] - _y[i - 1]) / (2 * h);
	}

	dydx[m - 1] = (_y[(m - 1) - 2] - 4 * _y[(m - 1) - 1] + 3 * _y[(m - 1)]) / (2 * h);
}

void gradientFunc(double func(const double x), double _x[], double dydx[], int m) {

	double h = _x[1] - _x[0];

	dydx[0] = (-3 * func(_x[0]) + 4 * func(_x[1]) - func(_x[2])) / (2 * h);

	for (int i = 1; i < m - 1; i++) {

		dydx[i] = (func(_x[i + 1]) - func(_x[i - 1])) / (2 * h);
	}

	dydx[m - 1] = (func(_x[(m - 1) - 2]) - 4 * func(_x[(m - 1) - 1]) + 3 * func(_x[(m - 1)])) / (2 * h);

}

void gradient2DFunc(double x[], double func(const double x), double dy2dx2[], int m) {
	double h = x[1] - x[0];

	// First Point:	Four-point forward difference
	dy2dx2[0] = (2 * func(x[0]) - 5 * func(x[1]) + 4 * func(x[2]) - func(x[3])) / (power(h, 2));

	// Mid Points:	Three-point central difference
	for (int i = 1; i < m - 1; i++) {

		dy2dx2[i] = (func(x[i - 1]) - 2 * func(x[i]) + func(x[i + 1])) / (power(h, 2));
	}

	// End Point:	Four-point backward difference
	dy2dx2[m - 1] = (-func(x[(m - 1) - 3]) + 4 * func(x[(m - 1) - 2]) - 5 * func(x[(m - 1) - 1]) + 2 * func(x[m - 1])) / (power(h, 2));
}

void acceleration(double x[], double y[], double dy2dx2[], int m) {
	double h = x[1] - x[0];

	// First Point:	Four-point forward difference
	dy2dx2[0] = (2 * y[0] - 5 * y[1] + 4 * y[2] - y[3]) / (power(h, 2));

	// Mid Points:	Three-point central difference
	for (int i = 1; i < m - 1; i++) {

		dy2dx2[i] = (y[i - 1] - 2 * y[i] + y[i + 1]) / (power(h, 2));
	}

	// End Point:	Four-point backward difference
	dy2dx2[m - 1] = (-y[(m - 1) - 3] + 4 * y[(m - 1) - 2] - 5 * y[(m - 1) - 1] + 2 * y[m - 1]) / (power(h, 2));
}

//Integration
double simpson13(double x[], double y[], int m) {
	double I = 0;
	double I_odd = 0;
	double I_even = 0;
	double h = x[1] - x[0];

	for (int i = 1; i < m; i = i + 2) {
		I_odd = I_odd + y[i];
	}
	for (int j = 2; j < m - 1; j = j + 2) {
		I_even = I_even + y[j];
	}

	I = (h / 3) * ((y[0] + y[m]) + (4 * I_odd) + (2 * I_even));

	return I;
}

double simpson38(double x[], double y[], int m) {
	double I = 0;
	double I_1 = 0;
	double I_2 = 0;
	double h = x[1] - x[0];

	for (int i = 1; i < m - 1; i = i + 3) {
		I_1 = I_1 + (y[i] + y[i + 1]);
	}
	for (int j = 3; j < m - 2; j = j + 3) {
		I_2 = I_2 + y[j];
	}

	I = ((h * 3) / 8) * ((y[0] + y[m]) + (3 * I_1) + (2 * I_2));

	return I;
}

double integral(double func(const double x), double a, double b, int n) {
	double I = 0;

	double I_odd = 0;
	double I_even = 0;

	double I_1 = 0;
	double I_2 = 0;

	double I13 = 0;
	double I38 = 0;

	double h = (b - a) / n;

	if (n % 2 == 0) { //simpson13
		for (int i = 1; i < n; i = i + 2) {
			I_odd = I_odd + func(a + (h * i));
		}
		for (int j = 2; j < n - 1; j = j + 2) {
			I_even = I_even + func(a + (h * j));
		}

		I = (h / 3) * ((func(a) + func(b)) + (4 * I_odd) + (2 * I_even));
	}

	else if (n % 3 == 0) { //simpson38
		for (int i = 1; i < n - 1; i = i + 3) {
			I_1 = I_1 + (func(a + (h * i)) + func(a + (h * (i + 1))));
		}
		for (int j = 3; j < n - 2; j = j + 3) {
			I_2 = I_2 + func(a + (h * j));
		}

		I = ((h * 3) / 8) * ((func(a) + func(b)) + (3 * I_1) + (2 * I_2));

	}

	else { //simpson13(0~n-3) + simpson38(n-3 ~ n) last 4 points
		for (int i = 1; i < (n - 3); i = i + 2) {
			I_odd = I_odd + func(a + (h * i));
		}
		for (int j = 2; j < (n - 3) - 1; j = j + 2) {
			I_even = I_even + func(a + (h * j));
		}
		I13 = (h / 3) * ((func(a) + func(b - h * 3) + (4 * I_odd) + (2 * I_even)));
		//end simpson13(0~n-3)

		I38 = ((3 * h) / 8) * (func(b - h * 3) + 3 * func(b - h * 2) + 3 * func(b - h) + func(b));

		I = I13 + I38;

	}

	return I;
}

//ODE
void odeEU(double y[], double odeFunc(const double t, const double y), const double t0, const double tf, const double h, const double y_init)
{
	// 
	// [BRIEF DESCRIPTION OF THE FUNCTION  GOES HERE]
	// 
		// Variable Initialization
	double K1 = 0, K2 = 0;
	int N = (tf - t0) / h + 1;

	//Initial Condition
	double t = t0;
	y[0] = y_init;

	// Euler Explicit ODE Method
	for (int i = 0; i < N - 1; i++) {
		// First-point Gradient
		// [YOUR CODE GOES HERE]	
		K1 = odeFunc(t, y[i]);

		// Estimate: yE(i+1)= y(i) + K1 * h;
		// [YOUR CODE GOES HERE]	
		y[i + 1] = y[i] + K1 * h;

		// Update Time step		
		t += h;
	}
}


void odeRK2(double y[], double odeFunc(const double t, const double y), const double t0, const double tf, const double h, const double y_init)
{
	// 
	// [BRIEF DESCRIPTION OF THE FUNCTION  GOES HERE]
	// 

		// Variable Initialization
	int N = (tf - t0) / h + 1;
	double y2 = 0;
	double t2 = 0;

	// Initial Condition
	double ti = t0;
	y[0] = y_init;

	// RK Design Parameters
	double C1 = 0.5;
	double C2 = 1 - C1;
	double alpha = 1;
	double beta = alpha;
	double K1 = 0, K2 = 0;

	// RK2 ODE Solver
	for (int i = 0; i < N - 1; i++) {

		// [First-point Gradient]
		K1 = odeFunc(ti, y[i]);

		// [Second-point Gradient]
		// Calculate t2=t(i)+alpha*h
		// [YOUR CODE GOES HERE]	
		t2 = ti + alpha * h;

		// Calculate y2 = y(i) + beta * K1 * h
		// [YOUR CODE GOES HERE]	
		y2 = y[i] + beta * K1 * h;

		// Calculate: K2   using t2 and y2
		// [YOUR CODE GOES HERE]	
		K2 = odeFunc(t2, y2);


		// Estimate: y(i+1) using RK2 
		// [YOUR CODE GOES HERE]	
		y[i + 1] = y[i] + (C1 * K1 + C2 * K2) * h;

		ti += h;
	}
}



void odeRK3(double y[], double odeFunc(const double t, const double y), const double t0, const double tf, const double h, const double y0)
{
	// 
	// [BRIEF DESCRIPTION OF THE FUNCTION  GOES HERE]
	// 
		// Variable Initialization
	int N = (tf - t0) / h + 1;
	double y2 = 0;
	double t2 = 0;
	double y3 = 0;
	double t3 = 0;

	// Initial Condition
	double ti = t0;
	y[0] = y0;

	// RK Design Parameters
	double C1 = 1.0 / 6.0;
	double C2 = 4.0 / 6.0;
	double C3 = C1;
	double alpha2 = 0.5;
	double alpha3 = 1.0;
	double beta21 = 0.5;
	double beta31 = -1.0;
	double beta32 = 2.0;
	double K1 = 0, K2 = 0, K3 = 0;


	// RK3 ODE
	for (int i = 0; i < N - 1; i++) {

		// [First-point Gradient]
		K1 = odeFunc(ti, y[i]);

		// [Second-point Gradient]	
		t2 = ti + alpha2 * h;

		// Calculate y2
		y2 = y[i] + beta21 * K1 * h;

		// Calculate: K2   using t2 and y2]	
		K2 = odeFunc(t2, y2);

		t3 = ti + alpha3 * h;
		y3 = y[i] + (beta31 * K1 + beta32 * K2) * h;

		K3 = odeFunc(t3, y3);


		// Estimate: y(i+1) using RK2 
		// [YOUR CODE GOES HERE]	
		y[i + 1] = y[i] + (C1 * K1 + C2 * K2 + C3 * K3) * h;

		ti += h;
	}

}


// ODE RK2 for 2nd order ODE 
void sys2RK2(double y1[], double y2[], void odeFuncSys(double dYdt[], const double t, const double Y[]), const double t0, const double tf, const double h, const double y1_init, const double y2_init)
{
	// 
	// [BRIEF DESCRIPTION OF THE FUNCTION  GOES HERE]
	// 

		// Variable Initialization
	int N = (tf - t0) / h + 1;
	double ti = t0;

	// Initial Condition	
	y1[0] = y1_init;
	y2[0] = y2_init;

	// RK Design Parameters
	// [YOUR CODE GOES HERE]	
	// [YOUR CODE GOES HERE]	
	// Examples:
	double K1[2] = { 0 };
	double K2[2] = { 0 };
	double Y[2] = { 0 };
	double Ky1 = 0, Kv1 = 0;
	double Ky2 = 0, Kv2 = 0;
	double alpha = 1;
	double beta = alpha;
	double C1 = 0.5;
	double C2 = 1 - C1;
	double t2 = 0;


	// RK2 ODE for 2nd ODE
	// [YOUR CODE GOES HERE]	
	// [YOUR CODE GOES HERE]
	for (int i = 0; i < N - 1; i++) {

		// slope 1 :							
		Y[0] = y1[i];
		Y[1] = y2[i];

		odeFuncSys(K1, ti, Y);   //dYdt = odeFunc(t(i),[y(i), v(i)]);

		Ky1 = K1[0];  // Ky1 = dYdt(1);
		Kv1 = K1[1];  // Kv1 = dYdt(2);

		t2 = ti + alpha * h;

		// slope 2 							
		Y[0] = Y[0] + beta * Ky1 * h;  //y2=y(i)+ beta*Ky1*h;
		Y[1] = Y[1] + beta * Kv1 * h;  //v2=v(i)+ beta*Kv1*h;

		odeFuncSys(K2, t2, Y);  // dYdt2=odeFunc(t2,[y2, v2]);



		Ky2 = K2[0];  // Ky2=dYdt2(1);
		Kv2 = K2[1];  // Kv2=dYdt2(2);

		y1[i + 1] = y1[i] + (C1 * Ky1 + C2 * Ky2) * h;	// y(i+1)=y(i)+(C1*Ky1+C2*Ky2)*h;
		y2[i + 1] = y2[i] + (C1 * Kv1 + C2 * Kv2) * h;	//v(i+1)=v(i)+(C1*Kv1+C2*Kv2)*h;		

		ti = ti + h;
	}

}

//linear regression & curve fitting
void linearRegression(double z_opt[], double xdata[], double ydata[], int dataN) {
	// Initialization	
	double Sx = 0;
	double Sxx = 0;
	double Sxy = 0;
	double Sy = 0;
	double a1 = 0;
	double a0 = 0;

	// Is length(X)~= length(Y) ? Exit: Continue 
	// NOTE: 
	//		int mx = sizeof(vecX) / sizeof(vecX[0]); // <-- Does not work inside a function
	int mx = dataN;

	// Solve for Sx, Sxx, Sy, Sxy, 	
	// [YOUR CODE GOES HERE]
	for (int i = 0; i < mx; i++) {
		double x = xdata[i];
		double y = ydata[i];
		Sx += x;
		Sxx += x * x;
		Sxy += x * y;
		Sy += y;
	}

	// Solve for a1, a2
	// [YOUR CODE GOES HERE]
	a1 = (mx * Sxy - Sx * Sy) / (mx * Sxx - Sx * Sx);
	a0 = (Sy - a1 * Sx) / mx;

	// Return z = [a0, a1]
	z_opt[0] = a0;
	z_opt[1] = a1;
}



// [YOUR COMMENT GOES HERE]
void expRegression(double z_opt[], double xdata[], double ydata[], int dataN) {
	// [YOUR CODE GOES HERE]
	// Initialization	
	double Sx = 0;
	double Sxx = 0;
	double Sxy = 0;
	double Sy = 0;
	double a1 = 0;
	double a0 = 0;
	double c1 = 0;
	double c0 = 0;

	// Is length(X)~= length(Y) ? Exit: Continue 
	// NOTE: 
	//		int mx = sizeof(vecX) / sizeof(vecX[0]); // <-- Does not work inside a function
	int mx = dataN;



	// Solve for Sx, Sxx, Sy, Sxy, 	
	for (int i = 0; i < mx; i++) {
		double x = xdata[i];
		double y = log(ydata[i]);   //rearrange y
		Sx += x;
		Sxx += x * x;
		Sxy += x * y;
		Sy += y;
	}

	// Solve for a1, a2
	// [YOUR CODE GOES HERE]
	c1 = (mx * Sxy - Sx * Sy) / (mx * Sxx - Sx * Sx);
	c0 = (Sy - c1 * Sx) / mx;

	a1 = c1;
	a0 = exp(c0);

	// Return z = [a0, a1]
	z_opt[0] = a0;
	z_opt[1] = a1;

}



