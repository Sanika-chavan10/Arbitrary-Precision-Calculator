#include "apc.h"
int cla_validation(int argc, char *argv[])
{
    if (argc == 4)
    {
        // Check whether the operator contains only one character
        if (argv[2][1] != '\0')
        {
            printf("================================================================\n");
            printf("Usage: ./a.out <number1> <operator> <number2>\n");
            printf("Operators: +, -, x or X, /, %%, ^\n");
            printf("================================================================\n");
            return FAILURE;
        }
        // Validate the operator
        else if (argv[2][0] != '+' && argv[2][0] != '-' && argv[2][0] != 'x' && argv[2][0] != 'X'  && argv[2][0] != '/' && argv[2][0] != '%' && argv[2][0] != '^')
        {
            printf("================================================================\n");
            printf("Usage: ./a.out <number1> <operator> <number2>\n");
            printf("Operators: +, -,x or X, /, %%, ^\n");
            printf("================================================================\n");
            return FAILURE;
        }
        // Validate the first operand
        int i = 1;
        while (argv[1][i] != '\0')
        {
            if (!isdigit(argv[1][i]))
            {
                printf("================================================================\n");
                printf("Usage: ./a.out <number1> <operator> <number2>\n");
                printf("Operators: +, -, x or X, /, %%, ^\n");
                printf("Example: ./a.out 123456789 + 987654321\n");
                printf("================================================================\n");
                return FAILURE;
            }
            i++;
        }

        // Validate the second operand
        i = 1;
        while (argv[3][i] != '\0')
        {
            if (!isdigit(argv[3][i]))
            {
                printf("================================================================\n");
                printf("Usage: ./a.out <number1> <operator> <number2>\n");
                printf("Operators: +, -, x or X, /, %%, ^\n");
                printf("Example: ./a.out 123456789 + 987654321\n");
                printf("================================================================\n");
                return FAILURE;
            }
            i++;
        }
    }
    else
    {
        // Display usage instructions when the argument count is incorrect
        printf("================================================================\n");
        printf("Usage: ./a.out <number1> <operator> <number2>\n");
        printf("Operators: +, -,x or X, /, %%, ^\n");
        printf("================================================================\n");
        return FAILURE;
    }
    return SUCCESS;
}