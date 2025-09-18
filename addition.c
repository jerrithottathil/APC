/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/


#include"apc.h"

int addition(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2)
{

    //checks if both lsit has -ve
    if(str1[0]=='-' || str2[0]=='-')
    {
	printf("-");
    }
    //takes a temp variable to traverse
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;
    int sum,val, carry = 0;

    //upto both list becomes null
    while (temp1 || temp2)
    {

	//if both are not null
	if (temp1 && temp2)
	{
	    //adds the datas in both linklist
	    val = (temp1->data + temp2->data + carry);
	    sum = val%10;
	    //if sum is like two digits one is taken as carry
	    carry = val/10;
	    temp1 = temp1->next;
	    temp2 = temp2->next;
	}

	//if list1 is not null
	else if (temp1)
	{
	    val = (temp1->data + carry);
	    sum = val%10;
	    carry = val/10;
	    temp1 = temp1->next;
	}
	//if list 2 is not null
	else if (temp2)
	{
	    val = (temp2->data + carry);
	    sum = val%10;
	    carry = val/10;
	    temp2 = temp2->next;
	}
	//nodes are created
	insert_first(headR, tailR, sum);

    }
    //if carry remains on last operation
    if (carry)
    {
        insert_first(headR, tailR, carry);
    }

    //prints the output
    print_result(*headR);

    return SUCCESS;
}

