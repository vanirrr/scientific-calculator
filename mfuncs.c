#include "mfuncs.h"
#include <math.h>
#include <stdio.h>

double ffact(int n) {
    if (n <= 1) return 1;
    double result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

static double wrap_angle(double x) {
    const double PI2 = 6.283185307179586; // 2*pi
    while (x > 3.141592653589793) x -= PI2;
    while (x < -3.141592653589793) x += PI2;
    return x;
}

double fsin(double x) {
    x = wrap_angle(x);
    double term = x;
    double sum = term;
    for (int n = 1; n < 15; n++) {
        term *= -x*x / ((2*n)*(2*n+1));
        sum += term;
    }
    return sum;
}

double fcos(double x) {
    x = wrap_angle(x);
    double term = 1;
    double sum = term;
    for (int n = 1; n < 15; n++) {
        term *= -x*x / ((2*n-1)*(2*n));
        sum += term;
    }
    return sum;
}


double ftan(double x) {
    double c = fcos(x);
    if (c == 0) {
        printf("Error: tan undefined\n");
        return 0;
    }
    return fsin(x)/c;
}


double fnsqrt(double x) {
    if (x < 0.0) {
        return -1.0;
    }
    if (x == 0.0) {
        return 0.0;
    }

    double guess = x > 1.0 ? x : 1.0;

    for (int i = 0; i < 20; i++) {
        guess = 0.5 * (guess + x / guess);
    }

    return guess;
}

double flog(double x) { return log10(x); }

double fln(double x) { return log(x); }

double fexp(double x) { return fexp(x); }

double fpow(double base, double exponent) {

    double x = base;

    for (int i = 1 ; i < exponent ; i++) {
        
        x = x*x;
    
    }

    return x;

}

double fabs(double x) {
    if (x < 0) {
        return -x;
    }
    else {
        return x;
    }
}

