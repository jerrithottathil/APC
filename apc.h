/**************************************************************************************************************************************************************
 *Author        : Jerry 
 *Date          : 25-08-2024
 *Title         : apc.h function
 *Description   : This function contains macros,functions and structures
 ***************************************************************************************************************************************************************/

#ifndef APC_H
#define APC_H

#define SUCCESS 0
#define FAILURE -1
#define MAX_SIZE 100

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct node
{
    struct node *prev;  //previous link of doubllinklist
    int data;        //data in each node
    struct node *next;  //next link of doubllinklist
} Dlist;

/* Function prototypes */
//validation
int read_and_validate(char *str1, char *str2, char *op);
//for creating the double linklist
int create_linklist(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, char *str1, char *str2);
//nodes are inserted firt
void insert_first(Dlist **head, Dlist **tail, int data);
//print the linklist
void print_list(Dlist *head);
//performs the operation selected
void menu(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2, int flag, char op);
//addtion operation
int addition(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2);
//insert node
void insert_new(Dlist **head, Dlist **tail, int data);
//substraction operation
int subtraction(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2);
//prints the output
void print_result(Dlist *head);
//performs the multiplication
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2);
//insert node at the last
int dl_insert_last(Dlist **head, Dlist **tail, int data);
//performs the division
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR, char *str1, char *str2);
//insert at the first
int res_insert_at_first(Dlist **headR, Dlist **tailR, int data);
//prints the division
void print(Dlist *headR);
//to reverse the list
void reverse_list(Dlist **head, Dlist **tail);
#endif

