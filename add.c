#include "apc.h"
int addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int carry = 0;
    // Traverse both operands
    while(tail1 != NULL || tail2 != NULL || carry != 0)
    {
        int sum = carry;
        // Add the current digit of the first operand
        if(tail1 != NULL)
        {
            sum = sum + tail1->data;
            tail1 = tail1->prev;
        }
        // Add the current digit of the second operand
        if(tail2 != NULL)
        {
            sum = sum + tail2->data;
            tail2 = tail2->prev;
        }
        carry = sum / 10;
        // Insert the result digit at the beginning of the result list
        if(insert_first(headR, tailR, sum % 10) == FAILURE)
        {
            return FAILURE;
        }
    }
    // Remove unnecessary leading zeros from the result
    remove_pre_zeros(headR);
    return SUCCESS;
}
