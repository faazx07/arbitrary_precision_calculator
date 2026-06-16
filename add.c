#include "add.h"
operand * add(operand * op1,operand * op2)//FUNCTION FOR ADDITION FUNCTION
{
    
    Dlist * temp;
    operand * res = malloc(sizeof(operand));//TO STORE THE RESULT
    if(!res) return NULL;
    res->head = NULL,res->tail = NULL;
    char digit1,digit2,carry = 0,sum;
    while(op1->tail || op2->tail || carry)//LOOP CONTINUES TILL BOTH OPERAND REACHES NULL AND THERE IS NO CARRY
    {
       
        Dlist * new_node = malloc(sizeof(Dlist));
        if(!new_node) return NULL;
        new_node->prev = NULL;
        new_node->next = NULL;
        
        if(op1->tail == NULL)//IF OP1 TAIL REACHES NULL THEN ASSUME THAT DIGIT AS ZERO
        {
            digit1 = 0;
        }
        else
        {
            digit1 = op1->tail->digit;
            
        }
        if(op2->tail == NULL)//IF OP2 TAIL REACHES NULL THEN ASSUME THAT DIGIT AS ZERO
        {
            digit2 = 0;
        }
        else{
            digit2 = op2->tail->digit;
        }

        //PERFORM ADDITION
        sum = digit1 + digit2 + carry;
        carry = sum / 10;
        sum = sum % 10;
        
        new_node->digit = sum;
        if(res->head == NULL)//FOR FIRST NODE
        {
            
            res->head = new_node;
            res->tail = new_node;
            

        }
        else
        {
            new_node->next = res->head;
            (res->head)->prev = new_node;
            res->head = new_node;
        }
        
        if(op1->tail)
        {
            temp = op1->tail;
            op1->tail = op1->tail->prev;
            free(temp);//FREEING THE NODES WHILE TRAVERSING
            
        }
        

        if(op2->tail)
        {
            temp = op2->tail;
            op2->tail = op2->tail->prev;
            free(temp);//FREEING THE NODES WHILE TRAVERSING
            
        }
        
    }

    return res;
}