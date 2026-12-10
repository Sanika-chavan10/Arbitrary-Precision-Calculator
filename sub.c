#include "apc.h"
int subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int sub = 0;
    int borrow = 0;
    // Subtract digits from right to left
    while(tail1 != NULL || tail2 != NULL)
    {
        int digit1 = 0, digit2 = 0;
        if(tail1 != NULL)
        {
            digit1 = tail1->data;
            tail1 = tail1->prev;
        }
        if(tail2 != NULL)
        {
            digit2 = tail2->data;
            tail2 = tail2->prev;
        }
        sub = digit1 - borrow - digit2;
        if(sub < 0)
        {
            sub = sub + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if(insert_first(headR, tailR, sub) == FAILURE)
            return FAILURE;
    }
    // Remove leading zeros from the result
    remove_pre_zeros(headR);
    return SUCCESS;
}
