#include <stdio.h>
#include <stdlib.h>

char *parse_and_format_result(const char *expr);

int main(void) {
    const char *tests[] = {"1+2*3", "sin(0)", "sqrt(4)", "2^3^2", "(1+2)*3", "10/0", "ln(1)", NULL};
    for (int i = 0; tests[i]; ++i) {
        char *res = parse_and_format_result(tests[i]);
        if (res) {
            printf("%s = %s\n", tests[i], res);
            free(res);
        } else {
            printf("%s -> ERROR\n", tests[i]);
        }
    }
    return 0;
}
