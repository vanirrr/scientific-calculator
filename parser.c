#include <stdio.h>


int parseSum();
int parseProduct();
int parseFactor();
int parseNumber();


char * x;

int parseProduct() {
    int fac1 = parseFactor();
    while (*x == '*') {
        ++x;
        int fac2 = parseFactor();
        fac1 = fac1 * fac2;
    }
    return fac1;
}

int parseSum() {
    int pro1 = parseProduct();
    while (*x == '+') {
        ++x;
        int pro2 = parseProduct();
        pro1 = pro1 + pro2;
    }
    return pro1;
}

int parseSub() {
    int pro1 = parseProduct();
    while (*x == '-') {
        ++x;
        int pro2 = parseProduct();
        pro1 = pro1 - pro2;
    }
    return pro1;
}

int parseFactor() {
    if (*x >= '0' && *x <= '9'){
        return parseNumber();
    }
    else if (*x == '(') {
        ++x;
        int sum = parseSub();
        ++x;
        return sum;
    }
    else {
        printf("Unexpected character: %c", *x);
    }
}

int parseNumber() {
    
    int number = 0;
    while (*x >= '0' && *x <= '9') {
        number = number * 10;
        number = number + *x - '0';
        ++x;
    }
    return number;

}

int main() {
    char input[100];
    printf("Enter an expression: ");
    scanf("%99s", input);
    x = input;
    int result = parseSub();
    printf("Result = %d", result);
}