/**************************************************************************************************************************************************************
 *Author        : Jerry 
 *Date          : 25-08-2024
 *Title         : validation function
 *Description   : This function is used to validate everything
 ***************************************************************************************************************************************************************/

#include "apc.h"
#include <ctype.h>

// Function to read and validate input strings and operation character
int read_and_validate(char *str1, char *str2, char *op)
{
    // Check if all inputs are provided
    if (str1 && str2 && op)
    {
        int i = 0;
        // Validate first string (str1)
        if (str1[0] == '-') // Allow a hyphen only as the first character
            i++; // Move to the next character

        // Loop through each character in str1 to check if it's a digit
        while (str1[i])
        {
            if (!isdigit(str1[i])) // If a non-digit character is found, print error and return FAILURE
            {
                printf("ERROR: invalid argument\n");
                return FAILURE;
            }
            i++; // Move to the next character
        }

        i = 0;
        // Validate second string (str2) similarly
        if (str2[0] == '-') // Allow a hyphen only as the first character
            i++;

        // Loop through each character in str2 to check if it's a digit
        while (str2[i])
        {
            if (!isdigit(str2[i])) // If a non-digit character is found, print error and return FAILURE
            {
                printf("ERROR: invalid argument\n");
                return FAILURE;
            }
            i++;
        }

        // Validate the operator
        if (op[0] != '+' && op[0] != '-' && op[0] != 'x' && op[0] != '/')
        {
            printf("ERROR: invalid argument\n"); // Print error if operator is invalid
            return FAILURE;
        }
    }
    else
    {
        printf("ERROR: pass three arguments\n"); // Print error if any of the inputs is missing
        return FAILURE;
    }

    return SUCCESS; // Return SUCCESS if all inputs are valid
}

// Function to display the menu and perform the selected operation
void menu(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2, int flag, char op)
{
    char option; // Variable to store user's choice to continue or exit

    do
    {
        /* Switch case to handle different operations based on the operator */
        switch (op)
        {
            case '+':
                // Perform addition or subtraction based on the flag
                if (!(flag % 2))
                    addition(head1, head2, tail1, tail2, headR, tailR, str1, str2);
                else
                    subtraction(head1, head2, tail1, tail2, headR, tailR, str1, str2);
                printf("Performing addition operation...\n");
                break;

            case '-':
                // Perform subtraction or addition based on the flag
                if (!(flag % 2))
                    subtraction(head1, head2, tail1, tail2, headR, tailR, str1, str2);
                else
                    addition(head1, head2, tail1, tail2, headR, tailR, str1, str2);
                printf("Performing subtraction operation...\n");
                break;

            case 'x':
                // Perform multiplication
                multiplication(head1, tail1, head2, tail2, headR, tailR, str1, str2);
                printf("Performing multiplication operation...\n");
                break;

            case '/':
                // Perform division
                reverse_list(head1, tail1);
                reverse_list(head2, tail2);
                int count = division(head1, tail1, head2, tail2, headR, tailR, str1, str2);
                printf("Performing division operation...\n");
                break;

            default:
                printf("Invalid Input:-( Try again...\n"); // Print error for invalid input
                break;
        }

        // Prompt user to continue or exit
        printf("Want to continue? Press [yY | nN]: ");
        scanf(" %c", &option); // Notice the space before %c to handle newline characters

    } while (option == 'y' || option == 'Y'); // Loop until the user chooses to exit
}

// Function to create linked lists from input strings
int create_linklist(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, char *str1, char *str2)
{
    int i = 0, data, flag = 0; // Initialize variables

    // Check for negative sign in the first string
    if (str1[0] == '-')
    {
        flag++;
        i = 1; // Start from the next character
    }

    // Loop through each character in str1 and create linked list
    for (i; str1[i] != '\0'; i++)
    {
        data = str1[i] - '0'; // Convert character to integer
        insert_first(head1, tail1, data); // Insert data into the linked list
    }

    i = 0; // Reset index for the second string
    // Check for negative sign in the second string
    if (str2[0] == '-')
    {
        flag++;
        i = 1; // Start from the next character
    }

    // Loop through each character in str2 and create linked list
    for (i; str2[i] != '\0'; i++)
    {
        data = str2[i] - '0'; // Convert character to integer
        insert_first(head2, tail2, data); // Insert data into the linked list
    }

    return flag; // Return the flag to indicate if any negative sign was present
}

// Function to insert a node at the beginning of the linked list
void insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new_node = malloc(sizeof(Dlist)); // Allocate memory for the new node
    if (!new_node) return; // Return if memory allocation fails

    new_node->data = data; // Set data in the new node
    new_node->prev = new_node->next = NULL; // Initialize pointers

    // If the list is empty, set both head and tail to the new node
    if (!(*head))
    {
        *head = *tail = new_node;
    }
    else
    {
        // Insert the new node at the beginning
        new_node->next = *head;
        (*head)->prev = new_node;
        *head = new_node;
    }
}

// Function to print the linked list
void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n"); // Print message if list is empty
    }
    else
    {
        printf("Head -> ");
        // Loop through each node and print its data
        while (head)
        {
            printf("%d <-", head->data);
            head = head->next;
            if (head)
                printf("> ");
        }
        printf(" Tail\n");
    }
}

// Function to print the result stored in the linked list
void print_result(Dlist *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n"); // Print message if list is empty
    }
    else
    {
        Dlist *temp = head; // Temporary pointer to traverse the list
        while (temp)
        {
            printf("%d", temp->data); // Print data of each node
            temp = temp->next; // Move to the next node
        }
    }
    printf("\n"); // Print newline at the end
}

// Function to reverse a doubly linked list
void reverse_list(Dlist **head, Dlist **tail)
{
    Dlist *current = *head; // Pointer to traverse the list
    Dlist *temp = NULL; // Temporary pointer for swapping

    // Loop through each node and swap the next and prev pointers
    while (current != NULL)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev; // Move to the next node (which is the previous node in the original order)
    }

    // Swap the head and tail pointers
    if (temp != NULL)
    {
        temp = *head;
        *head = *tail;
        *tail = temp;
    }
}

