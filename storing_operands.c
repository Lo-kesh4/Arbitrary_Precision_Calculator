#include "dll.h"

int storing_operand(char *str, Dlist **head, Dlist **tail) {
    int i = 0;
    int data;
    if(str[0] == '+' || str[0] == '-') {
        i = 1; // Skip the sign character
    }
    
    while (str[i] != '\0') {
        if (str[i] < '0' || str[i] > '9') {
            printf("Error: Invalid character '%c' in operand.\n", str[i]);
            return FAILURE;
        }
        data = str[i] - '0';
        if (dl_insert_last(head, tail, data) == FAILURE) {
            printf("Error: Memory allocation failed while storing operand.\n");
            return FAILURE;
        }
        i++;
    }
    return SUCCESS;
}