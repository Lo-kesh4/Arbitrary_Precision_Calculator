#ifndef DLL_H
#define DLL_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct Node {
    int data;
    struct Node *next;
    struct Node *prev;
} Dlist;

void print_list(Dlist *head);
int list_compare(Dlist *head1, Dlist *head2);
int validate_operand(char *str);
int delete(Dlist **head, Dlist **tail);

int storing_operand(char *str, Dlist **head, Dlist **tail);

int dl_insert_last(Dlist **head, Dlist **tail, int data);
int dl_insert_first(Dlist **head, Dlist **tail, int data);


int addition(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR);
int subtraction(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR);    
int multiplication(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR);
int division(Dlist **head1, Dlist **head2, Dlist **tail1, Dlist **tail2, Dlist **headR, Dlist **tailR);
#endif // DLL_H