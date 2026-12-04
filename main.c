#include "dll.h"

int main(int argc, char *argv[]) {
    printf("Arbitrary Precision Calculator\n");

    Dlist *head1 = NULL;
    Dlist *tail1 = NULL;

    Dlist *head2 = NULL;
    Dlist *tail2 = NULL;
    
    Dlist *headR = NULL;
    Dlist *tailR = NULL;


    int sign1 = 1;
    int sign2 = 1;
    int ret;
    if (argc < 2) {
        printf("Usage: %s <expression>\n", argv[0]);
        printf("Example: %s \"12345678901234567890 + 98765432109876543210\"\n", argv[0]);
        return 1;
    }
    /* Validate operator */
    if(argv[2][0] != '+' &&
       argv[2][0] != '-' &&
       argv[2][0] != 'x' &&
       argv[2][0] != '*' &&
       argv[2][0] != '/')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    if(argc != 4){
        printf("Error: Invalid number of arguments. Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        return 1;
    }

    if(validate_operand(argv[1]) == FAILURE || validate_operand(argv[3]) == FAILURE) {
        printf("Error: Invalid operand(s). Operands must be non-negative integers.\n");
        return 1;
    }

    if(argv[1][0] == '-') {
        sign1 = -1;
    }
    if(argv[3][0] == '-') {
        sign2 = -1;
    }

    storing_operand(argv[1], &head1, &tail1);
    storing_operand(argv[3], &head2, &tail2);

    if(argv[2][0] == '+') {
        if(sign1 == sign2) {
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            if(sign1 == -1) {
                printf("-");
            }
            print_list(headR);
        } else {
            ret = list_compare(head1, head2);
            if(ret == 0){
                dl_insert_first(&headR, &tailR, 0);
                print_list(headR);
            }else if(ret > 0){
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                if(sign1 == -1) {
                    printf("-");
                }
                print_list(headR);
            }else{
                subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                if(sign2 == -1) {
                    printf("-");
                }
                print_list(headR);
            }
        }
    }
    // Subtraction operation
    else if(argv[2][0] == '-')
    {
        if(sign1 != sign2){
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            if(sign1 == -1) {
                printf("-");
            }
            print_list(headR);
        }else{
            ret = list_compare(head1, head2);
            if(ret == 0){
                dl_insert_first(&headR, &tailR, 0);
                print_list(headR);
            }else if(ret > 0){
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                if(sign1 == -1) {
                    printf("-");
                }
                print_list(headR);
            }else{
                subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                if(sign2 == -1) {
                    printf("-");
                }
                print_list(headR);
            }
        }
    }

    else if(argv[2][0] == '*' || argv[2][0] == 'x') {
        multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
        if(!(headR->data == 0 && headR->next == NULL))
        {
            if(sign1 != sign2)
            {
                printf("-");
            }
        }
        print_list(headR);
    }
    else if(argv[2][0] == '/') {

        if(head2->data == 0 && head2->next == NULL){
            printf("Error: Division by zero is not allowed.\n");
        }else{
            division(&head1, &tail1, &head2, &tail2, &headR, &tailR);

            if(!(headR->data == 0 && headR->next == NULL))
            {
                if(sign1 != sign2)
                {
                    printf("-");
                }
                
            }
            print_list(headR);
        }
    }
    else {
        printf("Invalid operator\n");
        return FAILURE;
    }
    delete(&head1, &tail1);
    delete(&head2, &tail2);
    delete(&headR, &tailR);
    printf("\n");
    return 0;
}