#include "apc.h"
int division(node *head1, node *tail1, node *head2, node *tail2,node **headR, node **tailR)
{
    node *temph = NULL, *tempt = NULL;
    node *resh = NULL, *rest = NULL;
    // Check whether the second operand is empty
    if(head2 == NULL)
        return FAILURE;

    // Remove leading zeros from the divisor
    while(head2->next != NULL && head2->data == 0)
        head2 = head2->next;

    // Check whether the divisor is zero
    if(head2->data == 0 && head2->next == NULL)
        return FAILURE;

    while(head1 != NULL)
    {
        int count = 0;
        // Bring down next digit into the temporary list
        insert_last(&temph, &tempt, head1->data);
        // Remove unnecessary leading zeros
        remove_pre_zeros(&temph);

        if(temph == NULL)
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
            if(temph == NULL)
                tempt = NULL;
        }

        // Store the quotient digit in the result list
        insert_last(headR, tailR, count);
        head1 = head1->next;
    }

    // Remove leading zeros from the integer quotient
    remove_pre_zeros(headR);

    // Check whether a fractional part is required
    if(temph != NULL && !(temph->next == NULL && temph->data == 0))
    {
        // Insert decimal point marker into the result list
        insert_last(headR, tailR, -1);

        // Calculate up to 10 digits after the decimal point
        for(int i = 0; i < 10; i++)
        {
            // Stop if the remainder becomes zero
            if(temph == NULL || (temph->next == NULL && temph->data == 0))
                break;

            int count = 0;
            insert_last(&temph, &tempt, 0);
            // Subtract the divisor repeatedly to obtain the next quotient digit
            while(temph != NULL && (compare_list(temph, head2) == OPERAND1 ||
                   compare_list(temph, head2) == SAME))
            {
                count++;
                // Subtract the divisor from the current temporary number
                subtraction(tempt, tail2, &resh, &rest);
                free_list(&temph);
                // Update the temporary list with the new remainder
                temph = resh;
                tempt = rest;
                resh = NULL;
                rest = NULL;

                // Remove unnecessary leading zeros
                remove_pre_zeros(&temph);

                if(temph == NULL)
                    tempt = NULL;
            }
            // Store the calculated decimal digit
            insert_last(headR, tailR, count);
        }
    }
    return SUCCESS;
}