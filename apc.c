#include "apc.h"

// Convert the operand string into a doubly linked list of digits
int create_list(char *opr, node **head, node **tail)
{
    int i = 0;
    // Skip the sign character if present
    if(opr[i] == '-' || opr[i] == '+')
    {
        i++;
    }
    while(opr[i] != '\0')
    {
        int digit = opr[i] - '0';
        if(insert_last(head, tail, digit) == FAILURE)
        {
            return FAILURE;
        }
        i++;
    }
    return SUCCESS;
}

// Determine the signs of both operands and the resulting sign
int check_sign(char *argv[], char *sign1, char *sign2)
{
    // Get the sign of the first operand
    if(argv[1][0] == '-' || argv[1][0] == '+')
    {
        *sign1 = argv[1][0];
    }
    else
    {
        *sign1 = '+';
    }

    // Get the sign of the second operand
    if(argv[3][0] == '-' || argv[3][0] == '+')
    {
        *sign2 = argv[3][0];
    }
    else
    {
        *sign2 = '+';
    }

    // Return the result sign based on operand signs
    if(*sign1 == *sign2)
    {
        return '+';
    }
    else
    {
        return '-';
    }
}
// Make both operand lists equal in length by inserting leading zeros
int insert_leading_zeros(node **head1, node **tail1, node **head2, node **tail2)
{
    int count1 = 0, count2 = 0;
    node *temp1 = *head1;
    node *temp2 = *head2;

    // Count the number of digits in the first operand
    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    // Count the number of digits in the second operand
    while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    // Insert leading zeros into the first operand if it has less digits
    while(count1 < count2)
    {
        if(insert_first(head1, tail1, 0)==FAILURE)
        return FAILURE;
        count1++;
    }

    // Insert leading zeros into the second operand if it has fewer digits
    while(count2 < count1)
    {
        if(insert_first(head2, tail2, 0)==FAILURE)
        return FAILURE;
        count2++;
    }
    return SUCCESS;
}

// Compare two numbers represented by doubly linked lists
int compare_list(node *head1, node *head2)
{
    int count1 = 0, count2 = 0;
    node *temp1 = head1, *temp2 = head2;
    // Count the number of digits in the first operand
    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    // Count the number of digits in the second operand
    while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    // The number with more digits is greater
    if(count1 > count2)
    {
        return OPERAND1;
    }
    else if(count2 > count1)
    {
        return OPERAND2;
    }
    else
    {
        // If digit counts are equal, compare digits
        while(head1 != NULL && head2 != NULL)
        {
            if(head1->data > head2->data)
            {
                return OPERAND1;
            }
            else if(head2->data > head1->data)
            {
                return OPERAND2;
            }
            head1 = head1->next;
            head2 = head2->next;
        }
    }
    // Both operands are equal
    return SAME;
}

// Create a new node and insert it at the end of the linked list
int insert_last(node **head, node **tail, int data)
{
    // Allocate memory for the new node
    node *newnode = malloc(sizeof(node));

    if(newnode == NULL)
    return FAILURE;

    // Initialize the new node
    newnode->data = data;
    newnode->prev = *tail;
    newnode->next = NULL;

    // If the list is empty make the new node the first node
    if(*head == NULL)
    {
        *head = newnode;
    }
    else
    {
        // Link the previous last node to the new node
        (*tail) -> next = newnode;
    }

    // Update the tail pointer
    *tail = newnode;
    return SUCCESS;
}

// Create a new node and insert it at the beginning of the linked list
int insert_first(node **head, node **tail, int data)
{
    // Allocate memory for the new node
    node *newnode = malloc(sizeof(node));

    if(newnode == NULL)
    {
        return FAILURE;
    }
    newnode->data = data;
    newnode->prev = NULL;
    newnode->next = *head;

    // If the list is empty make the new node the last node too
    if(*head == NULL)
    {
        *tail = newnode;
    }
    else
    {
        // Update the previous pointer of the old first node
        (*head)->prev = newnode;
    }

    // Update the head pointer
    *head = newnode;
    return SUCCESS;
}

// Remove unnecessary leading zeros
void remove_pre_zeros(node **head)
{
    if(*head == NULL)
    return;
    node *temp = *head;

    // Delete leading zero nodes until a non-zero digit or last node is reached
    while(temp->next != NULL && temp->data == 0)
    {
        *head = temp->next;
        (*head)->prev = NULL;
        free(temp);
        temp = *head;
    }
}

// Display the number stored in the linked list
void print_list(node *head)
{
    while(head != NULL)
    {
        // Display -1 as a decimal point
        if(head->data == -1)
            printf(".");
        else
            printf("%d", head->data);

        head = head->next;
    }

    printf("\n");
}

// Deallocate all nodes of the linked list
void free_list(node **head)
{
    node *temp;
    // Traverse the list and free each allocated node
    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}
