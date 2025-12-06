#include "mfuncs.h"
#include <stdio.h>

// External error handling functions from parser.c
extern void set_error(const char *msg);

double ffact(int n) {
    if (n <= 1) return 1;
    double result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

static double wrap_angle(double x) {
    const double PI2 = 6.283185307179586; // 2*pi
    const double PI = 3.141592653589793;
    
    // Normalize to [-pi, pi] for better convergence
    while (x > PI) x -= PI2;
    while (x < -PI) x += PI2;
    return x;
}

double fsin(double x) {
    x = wrap_angle(x);
    double term = x;
    double sum = term;
    double x_squared = x * x;
    
    // Taylor series: sin(x) = x - x³/3! + x⁵/5! - x⁷/7! + ...
    for (int n = 1; n < 20; n++) {
        term *= -x_squared / ((2*n) * (2*n + 1));
        sum += term;
        // Early exit if term becomes negligible
        if (term < 1e-15 && term > -1e-15) break;
    }
    return sum;
}

double fcos(double x) {
    x = wrap_angle(x);
    double term = 1.0;
    double sum = term;
    double x_squared = x * x;
    
    // Taylor series: cos(x) = 1 - x²/2! + x⁴/4! - x⁶/6! + ...
    for (int n = 1; n < 20; n++) {
        term *= -x_squared / ((2*n - 1) * (2*n));
        sum += term;
        // Early exit if term becomes negligible
        if (term < 1e-15 && term > -1e-15) break;
    }
    return sum;
}


double ftan(double x) {
    double c = fcos(x);
    if (c == 0 || (c < 1e-10 && c > -1e-10)) {
        set_error("tan undefined at this value");
        return 0;
    }
    return fsin(x)/c;
}


double fnsqrt(double x) {
    if (x < 0.0) {
        set_error("sqrt of negative number");
        return 0.0;
    }
    if (x == 0.0) {
        return 0.0;
    }
    if (x == 1.0) {
        return 1.0;
    }

    // Newton's method: x_{n+1} = 0.5 * (x_n + a/x_n)
    double guess = x > 1.0 ? x : 1.0;
    double prev_guess;

    for (int i = 0; i < 50; i++) {
        prev_guess = guess;
        guess = 0.5 * (guess + x / guess);
        // Convergence check
        if (guess == prev_guess) break;
    }

    return guess;
}


double fln(double x) {
    if (x <= 0.0) {
        set_error("ln undefined for non-positive values");
        return 0.0;
    }
    
    if (x == 1.0) {
        return 0.0;
    }
    
    // Use series: ln(x) = 2 * sum((x-1)/(x+1))^(2n+1) / (2n+1)
    // This converges better for values near 1
    double y = 0.0;
    double term = (x - 1.0) / (x + 1.0);
    double term_squared = term * term;
    double current_term = term;

    for (int n = 1; n < 150; n += 2) {
        y += current_term / n;
        current_term *= term_squared;
        // Early exit if term becomes negligible
        if (current_term < 1e-15 && current_term > -1e-15) break;
    }

    return 2.0 * y;
}

double flog(double x) {
    if (x <= 0.0) {
        set_error("log undefined for non-positive values");
        return 0.0;
    }
    
    if (x == 1.0) {
        return 0.0;
    }
    
    return fln(x) / 2.302585092994046; // ln(10)
}

double fexp(double x) {
    // Handle special cases
    if (x > 100.0) {
        set_error("exp overflow");
        return 1e100; // Large value
    }
    if (x < -100.0) {
        return 0.0;
    }
    
    // Taylor series: e^x = 1 + x + x²/2! + x³/3! + ...
    double sum = 1.0;
    double term = 1.0;

    for (int n = 1; n < 50; n++) {
        term *= x / n;
        sum += term;
        // Early exit if term becomes negligible
        if (term < 1e-15 && term > -1e-15) break;
    }

    return sum;
}

double fpow(double base, double exponent) {
    // Handle special cases
    if (base == 0.0) {
        if (exponent < 0.0) {
            set_error("0 to negative power (division by zero)");
            return 0.0;
        }
        return 0.0;
    }
    
    if (exponent == 0.0) {
        return 1.0;
    }
    
    if (base < 0.0 && exponent != (int)exponent) {
        set_error("Negative base with non-integer exponent");
        return 0.0;
    }
    
    // Handle negative exponents: base^(-n) = 1/(base^n)
    double abs_exponent = exponent;
    int negative_exp = 0;
    if (exponent < 0.0) {
        abs_exponent = -exponent;
        negative_exp = 1;
    }
    
    // Handle integer exponents efficiently
    if (abs_exponent == (int)abs_exponent) {
        int int_exp = (int)abs_exponent;
        double result = 1.0;
        double current_base = base < 0.0 ? -base : base;
        
        // Binary exponentiation for efficiency
        while (int_exp > 0) {
            if (int_exp % 2 == 1) {
                result *= current_base;
            }
            current_base *= current_base;
            int_exp /= 2;
        }
        
        // Apply sign if base is negative and exponent is odd
        if (base < 0.0 && ((int)(exponent) % 2 == 1)) {
            result = -result;
        }
        
        if (negative_exp) {
            return 1.0 / result;
        }
        return result;
    }
    
    // Handle fractional exponents using logarithm and exponential
    // base^exponent = e^(exponent * ln(base))
    double abs_base = base < 0.0 ? -base : base;
    
    // Compute ln(abs_base)
    double ln_base = 0.0;
    double y = 0.0;
    double term = (abs_base - 1.0) / (abs_base + 1.0);
    double term_squared = term * term;
    double current_term = term;
    
    for (int n = 1; n < 100; n += 2) {
        y += current_term / n;
        current_term *= term_squared;
    }
    ln_base = 2.0 * y;
    
    // Compute e^(exponent * ln_base)
    double exponent_times_ln = exponent * ln_base;
    double sum = 1.0;
    double exp_term = 1.0;
    
    for (int n = 1; n < 30; n++) {
        exp_term *= exponent_times_ln / n;
        sum += exp_term;
    }
    
    if (negative_exp) {
        return 1.0 / sum;
    }
    return sum;
}

double fsq(double x) {
    return x * x;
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
        set_error("arcsin undefined for |x| > 1");
        return 0.0;
    }
    
    if (x == 0.0) {
        return 0.0;
    }
    if (x == 1.0) {
        return 1.5707963267948966; // pi/2
    }
    if (x == -1.0) {
        return -1.5707963267948966; // -pi/2
    }

    // Use Taylor series: arcsin(x) = x + x³/6 + 3x⁵/40 + ...
    double term = x;
    double sum = term;
    double x_squared = x * x;

    for (int n = 1; n < 30; n++) {
        term *= (x_squared * (2.0 * n - 1.0) * (2.0 * n - 1.0)) / (2.0 * n * (2.0 * n + 1.0));
        sum += term;
        if (term < 1e-15 && term > -1e-15) break;
    }

    return sum;
}

double farccos(double x) {
    if (x < -1.0 || x > 1.0) {
        set_error("arccos undefined for |x| > 1");
        return 0.0;
    }
    return 1.5707963267948966 - farcsin(x); // pi/2 - arcsin(x)
}

double farctan(double x) {
    if (x == 0.0) {
        return 0.0;
    }
    
    // For |x| > 1, use: arctan(x) = pi/2 - arctan(1/x) with appropriate sign
    if (x > 1.0) {
        return 1.5707963267948966 - farctan(1.0 / x);
    }
    if (x < -1.0) {
        return -1.5707963267948966 - farctan(1.0 / x);
    }
    
    // Taylor series for |x| <= 1: arctan(x) = x - x³/3 + x⁵/5 - x⁷/7 + ...
    double term = x;
    double sum = term;
    double x_squared = x * x;

    for (int n = 1; n < 30; n++) {
        term *= -x_squared;
        sum += term / (2.0 * n + 1.0);
        if (term < 1e-15 && term > -1e-15) break;
    }

    return sum;
}