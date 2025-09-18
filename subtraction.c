/*******************************************************************************************************************************************************************
 *Title			: Subtraction
 *Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
 *Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
 *Input Parameters	: head1: Pointer to the first node of the first double linked list.
 : tail1: Pointer to the last node of the first double linked list.
 : head2: Pointer to the first node of the second double linked list.
 : tail2: Pointer to the last node of the second double linked list.
 : headR: Pointer to the first node of the resultant double linked list.
 *Output			: Status (SUCCESS / FAILURE)
 *******************************************************************************************************************************************************************/

#include "apc.h" 

int subtraction(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2)
{


    // Handle negative numbers and determine the sign of the result
    if (str1[0] == '-' && str2[0] == '-')
    {

	long int i = atoi(str1);
	long int j = atoi(str2);
	if ((i * -1) > (j*-1))
	{
	    printf("-");
	}
    }
    else if (str1[0] == '-' && str2[0] != '-')
    {
	// Check if absolute value of str1 is greater than str2
	int i = atoi(str1);
	int j = atoi(str2);
	if ((i * -1) > j)
	{
	    printf("-");
	}
    }
    else if (str1[0] != '-' && str2[0] == '-')
    {
	// Check if absolute value of str2 is greater than str1
	int i = atoi(str1);
	int j = atoi(str2);
	if ((j * -1) > i)
	{
	    printf("-");
	}
    }
    else if (str1[0] != '-' && str2[0] != '-')
    {
	// Check if str2 is greater than str1
	int i = atoi(str1);
	int j = atoi(str2);
	if (j > i)
	{
	    printf("-");
	}
    }

    // Check if both numbers are equal
    if (strcmp(str1, str2) == 0)
    {
	printf("Result:0\n");  // Print result as 0 if numbers are equal
	return SUCCESS;
    }

    // Calculate lengths of both linked lists
    int l1 = 0;
    int l2 = 0;
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    while (temp1)
    {
	l1++;
	temp1 = temp1->next;
    }
    while (temp2)
    {
	l2++;
	temp2 = temp2->next;
    }   

    // Swap lists if necessary to ensure larger number is subtracted from
    temp1 = *tail1;
    temp2 = *tail2;
    if (l1 == l2)
    {
	while (temp1)
	{
	    if (temp1->data != temp2->data)
		break;
	    temp1 = temp1->prev;
	    temp2 = temp2->prev;
	}
	if (temp1 && temp1->data < temp2->data)
	{
	    // Swap heads and tails of the lists
	    temp1 = *head1;
	    *head1 = *head2;
	    *head2 = temp1;

	    temp2 = *tail1;
	    *tail1 = *tail2;
	    *tail2 = temp2;
	}
    }
    else if (l1 < l2)
    {
	// Swap heads and tails of the lists
	temp1 = *head1;
	*head1 = *head2;
	*head2 = temp1;

	temp2 = *tail1;
	*tail1 = *tail2;
	*tail2 = temp2;
    }
   // print_list(*head1);
    //print_list(*head2);

    // Perform subtraction on the linked lists
    temp1 = *head1;
    temp2 = *head2;
    int sum, carry = 0;


    while (temp1 != NULL || temp2 != NULL)
    {
	int num1 = 0, num2 = 0;

	if (temp1 != NULL)
	{
	    num1 = temp1->data;
	}

	if (temp2 != NULL)
	{
	    num2 = temp2->data;
	}

	int result = num1 - num2 - carry;

	if (result < 0)
	{
	    result = result + 10;
	    carry = 1;
	}
	else
	{
	    carry = 0;
	}

	insert_first(headR, tailR, result);

	if (temp1 != NULL)
	{
	    temp1 = temp1->next;
	}

	if (temp2 != NULL)
	{
	    temp2 = temp2->next;
	}
    }

    // Remove leading zeros from the result list
    while (*headR && (*headR)->data == 0)
    {
	Dlist *temp = *headR;
	*headR = (*headR)->next;
	if (*headR)
	    (*headR)->prev = NULL;
	free(temp);
    }

    // Print the result
    print_result(*headR);  // Display the result linked list
    return SUCCESS;  // Return success status
}

