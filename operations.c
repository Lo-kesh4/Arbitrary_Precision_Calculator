#include "dll.h"

int validate_operand(char *str) {
    int i = 0;
    if (str[0] == '+' || str[0] == '-') {
        i = 1; // Skip the sign character
    }
    
    while (str[i] != '\0') {
        if (str[i] < '0' || str[i] > '9') {
            return FAILURE; // Invalid character found
        }
        i++;
    }
    return SUCCESS; // Valid operand
}

void print_list(Dlist *head)
{
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
        // printf("Result: ",head->data);
        while (head != NULL && head->data == 0 && head->next != NULL)
        {
            Dlist *temp = head;
            head = head->next;
            head->prev = NULL;
            free(temp);
        }
	    while (head)		
	    {
		    printf("%d", head -> data);
		    head = head -> next;
	    }

	    //printf("NULL\n");
    }
}

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR){
    
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;
    
    int carry = 0;
    int data;

    while(temp1 != NULL || temp2 != NULL){

        if(temp1 != NULL && temp2 != NULL){
            // printf("%d\n",temp1->data);
            // printf("%d\n",temp2->data);
            data = temp1->data + temp2->data + carry;
            //printf("%d\n",data);
            if(data > 9)
            {
                data = data % 10;
                carry = 1;
            }else{
                carry = 0;
            }

            dl_insert_first(headR,tailR,data);

            temp1 = temp1->prev;
            temp2 = temp2->prev;
        }
        else if(temp1 != NULL){
            data = temp1->data + carry;
            if(data > 9){
                data = data%10;
                carry = 1;
            }else{
                carry = 0;
            }
            dl_insert_first(headR,tailR,data);
            temp1 = temp1->prev;
        }
        else
        {
            data = temp2->data + carry;

            if(data > 9){
                data = data%10;
                carry = 1;
            }else{
                carry = 0;
            }
            dl_insert_first(headR,tailR,data);
            temp2 = temp2->prev;
        }
        
    }
    if(carry == 1){
        dl_insert_first(headR, tailR,carry);
    }
    return SUCCESS;
}

int flag = 0;
int list_compare(Dlist *head1, Dlist *head2)
{
    int count1 = 0;
    int count2 = 0;

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    /* Count number of digits in list1 */
    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    /* Count number of digits in list2 */
    while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    /* Compare number of digits */
    if(count1 > count2)
    {
        return 1;
    }
    else if(count1 < count2)
    {
        return -1;
    }

    /* Same number of digits, compare digit by digit */
    while(head1 != NULL && head2 != NULL)
    {
        if(head1->data > head2->data)
        {
            return 1;
        }
        else if(head1->data < head2->data)
        {
            return -1;
        }

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR){
    Dlist *temp1;
    Dlist *temp2;

    int borrow = 0;
    int data;
    int ret;

    ret = list_compare(*head1, *head2);

    if(ret == 0){
        temp1 = *tail2;
        temp2 = *tail1;
        flag = 1;
    }else
    {
        temp1 = *tail1;
        temp2 = *tail2;
        flag = 0;
    }

    while(temp1 != NULL)
    {
        data = temp1->data - borrow;

        if(temp2 != NULL)
        {
            data = data - temp2->data;
            temp2 = temp2->prev;
        }

        if(data < 0){
            data = data + 10;
            borrow = 1;
        }else
        {
            borrow = 0;
        }
        
        dl_insert_first(headR, tailR, data);
        temp1 = temp1->prev;
    }

    while(*headR != NULL && (*headR)->data == 0)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        if(*headR != NULL)
            (*headR)->prev = NULL;
        free(temp);
    }


    return SUCCESS;
}

int delete(Dlist **head, Dlist **tail)
{
    if(*head == NULL)
    {
        *tail = NULL;
        return FAILURE;
    }

    while(*head != NULL)
    {
        Dlist *temp = *head;

        *head = (*head)->next;

        free(temp);
    }

    *tail = NULL;

    return SUCCESS;
}

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR){
    
    Dlist *temp1;
    Dlist *temp2;

    Dlist *headR1 = NULL;
    Dlist *tailR1 = NULL;
    
    Dlist *headR2 = NULL;
    Dlist *tailR2 = NULL;

    int count = 0;
    int data;
    int carry;

    *headR = NULL;
    *tailR = NULL;

    temp2 = *tail2;
    
    while(temp2 != NULL){
        carry = 0;
        
        headR1 = NULL;
        tailR1 = NULL;
        for(int i=0;i<count ; i++){
            dl_insert_last(&headR1, &tailR1,0);
        }

        temp1 = *tail1;
        while(temp1 != NULL){
            data = (temp1->data * temp2->data) + carry;
            dl_insert_first(&headR1,&tailR1, data % 10);
            carry = data / 10;
            temp1 = temp1->prev;
        }
        if(carry != 0){
            dl_insert_first(&headR1,&tailR1, carry);
        }

        headR2 = NULL;
        tailR2 = NULL;
        
        addition(headR,tailR, &headR1, &tailR1, &headR2, &tailR2);

        delete(headR,tailR);

        *headR = headR2;
        *tailR = tailR2;

        headR2 = NULL;
        tailR2 = NULL;

        delete(&headR1, &tailR1);

        temp2 = temp2->prev;
        count++;
    }

    return SUCCESS;
}

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR){

    Dlist *temp1;
    Dlist *temp2;

    Dlist *head3 = NULL;
    Dlist *tail3 = NULL;

    Dlist *headSub = NULL;
    Dlist *tailSub = NULL;

    int count;

    *headR = NULL;
    *tailR = NULL;

    if(*head2 == NULL){
        return FAILURE;
    }

    if((*head2)->data == 0 && (*head2)->next == NULL){
        printf("Division by zero is not allowed.\n");
        return FAILURE;
    }

    temp1 = *head1;
    temp2 = *head2;

    while(temp1 != NULL){
        // if(temp1->data == 0 ){
        //     temp1 = temp1->next;
        //     continue;
        // }else if(temp2->data == 0){
        //     temp2 = temp2->next;
        //     continue;
        // }
        dl_insert_last(&head3, &tail3, temp1->data);

        while((head3 != NULL) && (head3->data == 0) && (head3->next != NULL)){
            Dlist *temp = head3;

            head3 = head3->next;
            head3->prev = NULL;
            free(temp);
        }

        count = 0;

        while(head3 != NULL && list_compare(head3, *head2) >= 0){
            headSub = NULL;
            tailSub = NULL;

            subtraction(&head3, &tail3, head2, tail2, &headSub, &tailSub);

            delete(&head3, &tail3);

            head3 = headSub;
            tail3 = tailSub;

            count++;
        }

        dl_insert_last(headR, tailR, count);

        temp1 = temp1->next;
    }

    delete(&head3, &tail3);

    // while(*headR != NULL && (*headR)->data == 0 && (*headR)->next != NULL){
    //     Dlist *temp = *headR;
    //     *headR = (*headR)->next;
    //     (*headR)->prev = NULL;
    //     free(temp);
    // }

    return SUCCESS;

}