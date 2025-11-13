#include <stdio.h>
#include <string.h>
#include <math.h>

double parseExpression();
double parseProduct();
double parseFactor();
double parseNumber();

char *x;

double parseProduct() {
    double fac1 = parseFactor();
    while (*x == '*' || *x == '/') {
    char op = *x;
    ++x;
    double fac2 = parseFactor();
    if (op == '*')
        fac1 = fac1 * fac2;
    else
        fac1 = fac1 / fac2;
    }
    return fac1;
}

double parseExpression() {
    double value = parseProduct();
    while (*x == '+' || *x == '-') {
        char op = *x;
        ++x;
        double next = parseProduct();
        if (op == '+')
            value += next;
        else
            value -= next;
    }
    return value;
}

double parseFactor(){

    if(strncmp(x, "sin", 3) == 0) {
        x+=3;
        if (*x == '(') ++x;
        double val = parseExpression();
        if (*x = ')') ++x;
        return sin(val);
    }
    if(strncmp(x, "cos", 3) == 0) {
        x+=3;
        if (*x == '(') ++x;
        double val = parseExpression();
        if (*x = ')') ++x;
        return cos(val);
    }
    if(strncmp(x, "tan", 3) == 0) {
        x+=3;
        if (*x == '(') ++x;
        double val = parseExpression();
        if (*x == ')') ++x;
        return tan(val);
    }
    if(strncmp(x, "sqrt", 3) == 0) {
        x+=4;
        if (*x == '(') ++x;
        double val = parseExpression();
        if (*x == ')') ++x;
        return sqrt(val);
    }

    if (*x >= '0' && *x <= '9') {
        return parseNumber();
    } else if (*x == '(') {
        ++x;
        double val = parseExpression();
        if (*x == ')') ++x;
        return val;
    } else {
        printf("Unexpected character: %c\n", *x);
        return 0.0;
    }
}

double parseNumber() {
    double number = 0.0;

    // integer part
    while (*x >= '0' && *x <= '9') {
        number = number * 10.0 + (*x - '0');
        ++x;
    }

    // fractional part
    if (*x == '.') {
        ++x;
        double weight = 0.1;
        while (*x >= '0' && *x <= '9') {
            number += (*x - '0') * weight;
            weight /= 10.0;
            ++x;
        }
    }

    return number;
}

int main() {
    char input[100];
    printf("Enter an expression: ");
    scanf("%99s", input);
    x = input;

    double result = parseExpression();
    printf("Result = %g\n", result);

    return 0;
}
