#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../../include/myNP_22000814.h"


int main(int argc, char* argv[])
{

	double xdeg = 60;
	double x = PI / 3;
	double sinN = 0;
	double cosN = 0;
	double expN = 0;
	double N = 0;
	double sinDeg = 0;

	/*===== Select the function to call =====*/
	sinN = sinTaylor(x);  // in [rad]
	cosN = cosTaylor(x);
	expN = expTaylor(x);

	printf("\n\n");
	printf("=======================================\n");
	printf("    sin( %f[rad] ) Calculation   \n", x);
	printf("=======================================\n");
	printf("   -  My     result = %3.12f    \n", sinN);
	printf("   -  Math.h result = %3.12f    \n", sin(x));
	printf("   -  absolute err. = %3.12f    \n", sinN - sin(x));
	printf("=======================================\n");


	sinDeg = sindTaylor(xdeg); // in [deg]
	printf("\n\n");
	printf("=======================================\n");
	printf("    sin( %f[deg] ) Calculation   \n", xdeg);
	printf("=======================================\n");
	printf("   -  My     result = %3.12f    \n", sinDeg);
	printf("=======================================\n");

	printf("\n\n");
	printf("=======================================\n");
	printf("    cos( %f[rad] ) Calculation   \n", x);
	printf("=======================================\n");
	printf("   -  My     result = %3.12f    \n", cosN);
	printf("   -  Math.h result = %3.12f    \n", cos(x));
	printf("   -  absolute err. = %3.12f    \n", cosN - cos(x));
	printf("=======================================\n");

	printf("\n\n");
	printf("=======================================\n");
	printf("    exp( %f[rad] ) Calculation   \n", x);
	printf("=======================================\n");
	printf("   -  My     result = %3.12f    \n", expN);
	printf("   -  Math.h result = %3.12f    \n", exp(x));
	printf("   -  absolute err. = %3.12f    \n", expN - exp(x));
	printf("=======================================\n");


	system("pause");
	return 0;
}


