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