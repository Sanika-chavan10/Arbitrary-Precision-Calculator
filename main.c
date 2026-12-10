/*  Name : Sanika Chavan
	ID : 26018_077
	Project Name : Arbitrary Precision Calculator
	Start Date : 25/11/2026
	End Date :  04/12/2026  */

#include "apc.h"
int main(int argc, char *argv[])
{
	node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
	// Validation
	if (cla_validation(argc, argv) == FAILURE)
	{
		return FAILURE;
	}
	// Create operand lists
	create_list(argv[1], &head1, &tail1);
	create_list(argv[3], &head2, &tail2);
	char oper, sign1, sign2, result_sign = '+';
	oper = argv[2][0];
	check_sign(argv, &sign1, &sign2);
	// Insert leading zeros
	insert_leading_zeros(&head1, &tail1, &head2, &tail2);
	switch (oper)
	{
	case '+':
		if (sign1 == sign2)
		{
			if (addition(tail1, tail2, &headR, &tailR) == FAILURE)
			{
				printf("Error: Addition operation failed.\n");
				return FAILURE;
			}
			result_sign = sign1;
		}
		else
		{
			if (compare_list(head1, head2) == OPERAND1 || compare_list(head1, head2) == SAME)
			{
				if (subtraction(tail1, tail2, &headR, &tailR) == FAILURE)
				{
					printf("Error: Addition operation failed.\n");
					return FAILURE;
				}
				result_sign = sign1;
			}
			else
			{
				if (subtraction(tail2, tail1, &headR, &tailR) == FAILURE)
				{
					printf("Error: Addition operation failed.\n");
					return FAILURE;
				}
				result_sign = sign2;
			}
		}
		break;
	case '-':
		if (sign1 != sign2)
		{
			addition(tail1, tail2, &headR, &tailR);
			result_sign = sign1;
		}
		else
		{
			if (compare_list(head1, head2) == OPERAND1 || compare_list(head1, head2) == SAME)
			{
				if (subtraction(tail1, tail2, &headR, &tailR) == FAILURE)
				{
					printf("Error: Subtraction operation failed.\n");
					return FAILURE;
				}
				result_sign = sign1;
			}
			else
			{
				if (subtraction(tail2, tail1, &headR, &tailR) == FAILURE)
				{
					printf("Error: Subtraction operation failed.\n");
					return FAILURE;
				}
				result_sign = (sign1 == '+') ? '-' : '+';
			}
		}
		break;
	case 'x':
	case 'X':
		if (sign1 == sign2)
		{
			result_sign = '+';
		}
		else
		{
			result_sign = '-';
		}
		if (multiplication(tail1, tail2, &headR, &tailR) == FAILURE)
		{
			printf("Error: Multiplication operation failed.\n");
			return FAILURE;
		}
		break;

	case '/':
		if (sign1 == sign2)
		{
			result_sign = '+';
		}
		else
		{
			result_sign = '-';
		}
		if (division(head1, tail1, head2, tail2, &headR, &tailR) == FAILURE)
		{
			printf("Error: Division by zero is not allowed.\n");
			return FAILURE;
		}
		break;
	case '%':
		if (modulus(head1, tail1, head2, tail2, &headR, &tailR) == FAILURE)
		{
			printf("Error: Modulus by zero is not allowed.\n");
			return FAILURE;
		}
		result_sign = sign1;
		break;
	case '^':
		if (sign2 == '-')
		{
			printf("Error: Negative exponent is not supported.\n");
			return FAILURE;
		}
		if (power(head1, tail1, head2, tail2, &headR, &tailR) == FAILURE)
		{
			printf("Error: Power operation failed.\n");
			return FAILURE;
		}
		if (sign1 == '-' && tail2->data % 2 != 0)
			result_sign = '-';
		else
			result_sign = '+';
		break;
	default:
		printf("Invalid operator\n");
		return FAILURE;
	}
	// Print result
	printf("=======================================================\n");
	printf("           ARBITRARY PRECISION CALCULATOR              \n");
	printf("=======================================================\n\n");
	printf("Operand 1 : ");
	remove_pre_zeros(&head1);
	print_list(head1);
	printf("Operator  : ");
	printf("%c\n",argv[2][0]);
	printf("Operand 2 : ");
	remove_pre_zeros(&head2);
	print_list(head2);
	printf("--------------------------------------------\n");
	printf("RESULT    = ");
	if (result_sign == '-')
	{
		printf("-");
	}
	print_list(headR);
	printf("--------------------------------------------\n");
	printf("\n=======================================================\n\n");
	return SUCCESS;
}