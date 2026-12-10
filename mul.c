#include "apc.h"

int multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    int carry, count = 0;
    node *temp;
    node *tempres1h = NULL, *tempres1t = NULL;
    node *tempres2h = NULL, *tempres2t = NULL;

    // Multiply each digit of the second operand
    while(tail2 != NULL)
    {
        temp = tail1;
        carry = 0;
        // Multiply digits and calculate carry
        while(temp != NULL)
        {
            int product = temp->data * tail2->data + carry;
            carry = product / 10;
            insert_first(&tempres1h, &tempres1t, product % 10);
            temp = temp->prev;
        }

        // Insert remaining carry
        if(carry != 0)
        {
            insert_first(&tempres1h, &tempres1t, carry);
        }
        // Append zeros according to digit position
        for(int i = 0; i < count; i++)
        {
            insert_last(&tempres1h, &tempres1t, 0);
        }

        *headR = NULL;
        *tailR = NULL;
        // Add intermediate results
        addition(tempres1t, tempres2t, headR, tailR);
        tempres1h = NULL;
        tempres1t = NULL;
        tempres2h = *headR;
        tempres2t = *tailR;
        tail2 = tail2->prev;
        count++;
    }
    // Remove leading zeros from the result
    remove_pre_zeros(headR);
    return SUCCESS;
}