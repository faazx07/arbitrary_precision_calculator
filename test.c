//operand making test
#if 0
#include <stdio.h>
#include <stdlib.h>
typedef int data;
typedef struct Dlist {

    data digit;
    struct Dlist *next ;
    struct Dlist * prev;
}Dlist;

typedef struct operand {

    Dlist ** head;
    Dlist ** tail;
}operand;
operand * print(operand * op)
{
    Dlist * temp = *op->head;
    while(temp)
    {
        printf("\n%d..",temp->digit);
        temp = temp->next;
    }
}
int main()
{
    char * operand1 = "1234";
    int i = 0;
    operand op ;
    op.head = malloc(sizeof(Dlist *));
    op.tail = malloc(sizeof(Dlist *));

    *op.head = NULL;
    *op.tail = NULL;
    
    while(operand1[i])
    {
        Dlist * new_node = malloc(sizeof(Dlist));
        if(!new_node) return 0;
            
        new_node->prev = NULL;
        new_node->digit = operand1[i] - '0';
        new_node->next = NULL;

        if(*op.head == NULL)
        {
            
            *op.head = new_node;
            *op.tail = new_node;
        }
        else
        {

            new_node->prev = *op.tail;
            (new_node->prev)->next = new_node;
            *op.tail = new_node;
        }

        i++;
    }
    // Dlist * temp = *op.head;
    // while(temp)
    // {
    //     printf("\n%d..",temp->digit);
    //     temp = temp->next;
    // }
    print(&op);
}
#endif