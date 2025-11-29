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


double fln(double x) {
    if (x <= 0.0) {
        printf("Error: ln undefined for non-positive values\n");
        return 0.0;
    }

    double y = 0.0;
    double term = (x - 1) / (x + 1);
    double term_squared = term * term;
    double current_term = term;

    for (int n = 1; n < 100; n += 2) {
        y += current_term / n;
        current_term *= term_squared;
    }

    return 2 * y;
}

double flog(double x) {
    if (x <= 0.0) {
        printf("Error: log undefined for non-positive values\n");
        return 0.0;
    }
    return fln(x) / 2.302585092994046; // ln(10)
}

double fexp(double x) { 
    double sum = 1.0;
    double term = 1.0;

    for (int n = 1; n < 30; n++) {
        term *= x / n;
        sum += term;
    }

    return sum;
}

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

double farcsin(double x) {
    if (x < -1.0 || x > 1.0) {
        printf("Error: arcsin undefined for |x| > 1\n");
        return 0.0;
    }

    double term = x;
    double sum = term;

    for (int n = 1; n < 15; n++) {
        term *= (x * x * (2 * n - 1) * (2 * n - 1)) / (2 * n * (2 * n + 1));
        sum += term;
    }

    return sum;
}

double farccos(double x) {
    if (x < -1.0 || x > 1.0) {
        printf("Error: arccos undefined for |x| > 1\n");
        return 0.0;
    }
    return 1.5707963267948966 - farcsin(x); // pi/2 - arcsin(x)
}

double farctan(double x) {
    double term = x;
    double sum = term;

    for (int n = 1; n < 15; n++) {
        term *= -x * x;
        sum += term / (2 * n + 1);
    }

    return sum;
}