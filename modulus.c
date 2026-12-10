#include "apc.h"

int modulus(node *head1, node *tail1, node *head2, node *tail2,node **headR, node **tailR)
{
    node *temph = NULL, *tempt = NULL;
    node *resh = NULL, *rest = NULL;

    // Check whether the second operand is empty
    if (head2 == NULL)
        return FAILURE;

    // Remove leading zeros from the second operand
    while (head2->next != NULL && head2->data == 0)
        head2 = head2->next;

    // Check whether the divisor is zero
    if (head2->data == 0 && head2->next == NULL)
        return FAILURE;

    // Process each digit of the first operand
    while (head1 != NULL)
    {
        int count = 0;
        // Bring down the next digit into the temporary list
        insert_last(&temph, &tempt, head1->data);

        // Remove unnecessary leading zeros
        remove_pre_zeros(&temph);

        if (temph == NULL)
            tempt = NULL;

        // Subtract the divisor repeatedly until the remainder is smaller
        while(temph != NULL && (compare_list(temph, head2) == OPERAND1 ||
               compare_list(temph, head2) == SAME))
        {
            // Count the number of successful subtractions
            count++;
            subtraction(tempt, tail2, &resh, &rest);

            // Free the previous temporary list
            free_list(&temph);

            // Update the temporary list with the subtraction result
            temph = resh;
            tempt = rest;
            resh = NULL;
            rest = NULL;

            // Remove unnecessary leading zeros from the remainder
            remove_pre_zeros(&temph);

            if (temph == NULL)
                tempt = NULL;
        }
        head1 = head1->next;
    }

    // Store the final remainder as the result
    *headR = temph;
    *tailR = tempt;
    // Remove unnecessary leading zeros from the result
    remove_pre_zeros(headR);

    // If the result list is empty, insert zero
    if (*headR == NULL)
    {
        *tailR = NULL;
        insert_last(headR, tailR, 0);
    }

    return SUCCESS;
}