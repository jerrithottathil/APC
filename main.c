/**************************************************************************************************************************************************************
 *Author        : Jerry 
 *Date          : 25-08-2024
 *Title         : main function
 *Description   : This function is used to call the respective operations
 ***************************************************************************************************************************************************************/

#include "apc.h"

int main(int argc, char *argv[])
{
    //checks argument passed is three
    if (argc < 4)
    {
        printf("Usage: %s <string1> <operator> <string2>\n", argv[0]);
        return 1;
    }
    /* Code for reading the inputs */
    char str1[MAX_SIZE], str2[MAX_SIZE], option;
    char op;
    // copying the two operands
    strcpy(str1, argv[1]);
    strcpy(str2, argv[3]);
    op = argv[2][0]; // Read operator from the command line
    //checks lenght of operator
    if (strlen(argv[2]) != 1)
    {
        printf("Invalid operator. Please provide a single character operator.\n");
        return 1;
    }
    //calls the validation
    if (read_and_validate(str1, str2, &op) != SUCCESS)
    {
        printf("Validation failed.\n");
        return 1;
    }
    /* Declare the pointers for double linklist */
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;
    //creates double linklist
    int flag = create_linklist(&head1, &head2, &tail1, &tail2, str1, str2);
    //call the respective operation
    menu(&head1, &head2, &tail1, &tail2, &headR, &tailR,str1,str2,flag,op);

    return 0;
}
