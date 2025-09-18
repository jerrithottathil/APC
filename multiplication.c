/*******************************************************************************************************************************************************************
 *Title                 : Multiplication
 *Description           : This function performs multiplication of two given large numbers and stores the result in the resultant list.
 *Prototype             : int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
 *Input Parameters      : head1: Pointer to the first node of the first double linked list.
                          tail1: Pointer to the last node of the first double linked list.
                          head2: Pointer to the first node of the second double linked list.
                          tail2: Pointer to the last node of the second double linked list.
                          headR: Pointer to the first node of the resultant double linked list.
 *Output                : Status (SUCCESS / FAILURE)
 *******************************************************************************************************************************************************************/

#include "apc.h"

// Function to multiply two large numbers represented as linked lists
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2)
{
    // Check and print the negative sign based on the input numbers
    if (str1[0] != '-' && str2[0] == '-')
    {
        printf("-");
    }
    else if (str1[0] == '-' && str2[0] != '-')
    {
        printf("-");
    }

    // Remove leading '-' signs for actual computation
    if (str1[0] == '-')
        str1++;
    if (str2[0] == '-')
        str2++;

    // Get the lengths of the input strings (numbers)
    int l1 = strlen(str1);
    int l2 = strlen(str2);

    // Initialize pointers for swapping lists if necessary
    Dlist *swap1 = *head1;
    Dlist *swap2 = *head2;

    // Swap lists if the second number is larger to optimize multiplication
    if (l1 < l2)
    {
        swap1 = *head1;
        *head1 = *head2;
        *head2 = swap1;

        swap2 = *tail1;
        *tail1 = *tail2;
        *tail2 = swap2;
    }

    Dlist *temp1 = *head1; // Pointer to traverse the first linked list
    Dlist *temp2; // Pointer to traverse the second linked list
    int carry, flag = 0, multicarry = 0, val, sum, count = 0; // Initialize necessary variables

    // Traverse each digit of the first number
    while (temp1)
    {
        flag++; // Increment flag to track position
        carry = 0;
        multicarry = 0;
        count = 0;
        temp2 = *head2; // Reset pointer to the start of the second number
        Dlist *temp3 = *headR; // Pointer to the resultant linked list
        int i = 1;

        // Move to the correct position in the result linked list
        while (i != flag)
        {
            temp3 = temp3->next;
            i++;
        }

        // Traverse each digit of the second number
        while (temp2)
        {
            // Calculate product and carry
            val = temp2->data * temp1->data + carry;
            sum = val % 10;
            carry = val / 10;

            // If this is the first multiplication pass, insert nodes directly
            if (flag == 1)
            {
                dl_insert_last(headR, tailR, sum);
            }
            else
            {
                if (temp3)
                {
                    // Add to the existing result and manage carry
                    val = temp3->data + sum + multicarry;
                    temp3->data = val % 10;
                    multicarry = val / 10;

                    temp3 = temp3->next; // Move to the next node in result
                }
                else
                {
                    // Insert the remaining sum and carry
                    dl_insert_last(headR, tailR, (sum + multicarry));
                }
            }

            temp2 = temp2->next; // Move to the next node in the second list
        }

        // If there's a remaining carry after finishing the second list, add it to the result
        if (carry)
            dl_insert_last(headR, tailR, carry);

        temp1 = temp1->next; // Move to the next node in the first list
    }

    // Reverse the resultant linked list to correct the order
    reverse_list(headR, tailR);
    print_result(*headR); // Print the final multiplication result

    return SUCCESS; // Return status
}

// Function to insert a node at the end of a doubly linked list
int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for a new node
    Dlist *new = malloc(sizeof(Dlist));

    // Validate memory allocation
    if (!new)
        return FAILURE;

    // Initialize the new node with data
    new->data = data;
    new->prev = new->next = NULL;

    // Check if the list is empty
    if (!(*head))
    {
        *head = *tail = new; // The new node is now the head and tail
        return SUCCESS;
    }

    // If the list is not empty, add the new node to the end
    (*tail)->next = new;
    new->prev = *tail;
    *tail = new; // Update the tail to the new node
    return SUCCESS;
}

