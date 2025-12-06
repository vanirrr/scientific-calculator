#include <stdio.h>
#include <string.h>

int main () {

    char yes[] = "1+1";
    char expresssion[20];
    
    printf("Enter an expression: ");
    fgets(expresssion, sizeof(expresssion), stdin);

    if (strcmp(expresssion, yes) == 0) {
        printf("Result = ");
        printf("Hello world!\n");
    }
    

}