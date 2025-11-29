#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "mfuncs.h"

char *x;

double parseExpression();
double parseProduct();
double parsePower();
double parseFactor();
double parseNumber();
void skipWhitespace();

void skipWhitespace()
{
    while (*x == ' ' || *x == '\t')
        ++x;
}

double parseExpression()
{
    skipWhitespace();
    double value = parseProduct();
    skipWhitespace();
    while (*x == '+' || *x == '-')
    {
        char op = *x++;
        double next = parseProduct();
        value = (op == '+') ? value + next : value - next;
        skipWhitespace();
    }
    return value;
}

double parseProduct()
{
    skipWhitespace();
    double value = parsePower();
    skipWhitespace();
    while (*x == '*' || *x == '/')
    {
        char op = *x++;
        double next = parsePower();
        if (op == '*')
        {
            value *= next;
        }
        else
        {
            if (next == 0.0)
            {
                printf("Error: division by zero\n");
                return NAN;
            }
            value /= next;
        }
        skipWhitespace();
    }
    return value;
}

double parsePower()
{
    skipWhitespace();
    double base = parseFactor();
    skipWhitespace();
    if (*x == '^')
    {
        ++x;
        double exponent = parsePower();
        base = fpow(base, exponent);
    }
    return base;
}

double parseFactor()
{
    skipWhitespace();

    if (*x == '+')
    {
        ++x;
        return parseFactor();
    }
    if (*x == '-')
    {
        ++x;
        return -parseFactor();
    }

    double val = 0.0;

    if (strncmp(x, "e", 1) == 0)
    {
        x += 1;
        val = 2.718281828459045;
    }
    
    else if (strncmp(x, "arcsin", 6) == 0)
    {
        x += 6;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after arcsin\n");
            return NAN;
        }
        val = farcsin(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "arccos", 6) == 0)
    {
        x += 6;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after arccos\n");
            return NAN;
        }
        val = farccos(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "arctan", 6) == 0)
    {
        x += 6;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after arctan\n");
            return NAN;
        }
        val = farctan(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }

    else if (strncmp(x, "sqrt", 4) == 0)
    {
        x += 4;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after sqrt\n");
            return NAN;
        }
        val = fnsqrt(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "sin", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after sin\n");
            return NAN;
        }
        val = fsin(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "cos", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after cos\n");
            return NAN;
        }
        val = fcos(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "tan", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after tan\n");
            return NAN;
        }
        val = ftan(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "log", 3) == 0)
    {
        x += 3;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after log\n");
            return NAN;
        }
        val = flog(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "ln", 2) == 0)
    {
        x += 2;
        skipWhitespace();
        if (*x++ != '(')
        {
            printf("Error: expected '(' after ln\n");
            return NAN;
        }
        val = fln(parseExpression());
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else if (strncmp(x, "exp", 3) == 0)
    {
        x += 3;
        skipWhitespace();

        if (*x != '(')
        {
            printf("Error: expected '(' after exp\n");
            return NAN;
        }
        x++;

        val = parseExpression();

        if (*x != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
        x++;

        val = fexp(val);
    }
    else if (strncmp(x, "pi", 2) == 0)
    {
        x += 2;
        val = 3.141592653589793;
    }
    else if (isdigit(*x))
    {
        val = parseNumber();
    }
    else if (*x == '(')
    {
        ++x;
        val = parseExpression();
        if (*x++ != ')')
        {
            printf("Error: expected ')'\n");
            return NAN;
        }
    }
    else
    {
        printf("Error: unexpected character '%c'\n", *x);
        return NAN;
    }

    skipWhitespace();

    if (*x == '!')
    {
        ++x;
        if (val < 0 || val != floor(val))
        {
            printf("Error: factorial requires non-negative integer\n");
            return NAN;
        }
        val = ffact((int)val);
    }

    return val;
}

double parseNumber()
{
    double number = 0.0;
    int decimalFound = 0;
    double decimalPlace = 1.0;

    while (isdigit(*x) || (*x == '.' && !decimalFound))
    {
        if (*x == '.')
        {
            decimalFound = 1;
            ++x;
            continue;
        }
        if (!decimalFound)
        {
            number = number * 10.0 + (*x - '0');
        }
        else
        {
            decimalPlace /= 10.0;
            number += (*x - '0') * decimalPlace;
        }
        ++x;
    }
    return number;
}

int main()
{
    char input[100];
    printf("Enter an expression: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    x = input;

    double result = parseExpression();

    skipWhitespace();
    if (*x != '\0')
    {
        printf("Error: unexpected characters '%s'\n", x);
        return 1;
    }

    if (isnan(result))
    {
        printf("Calculation failed\n");
        return 1;
    }

    printf("Result = %g\n", result);
    return 0;
}