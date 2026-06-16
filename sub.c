#include "sub.h"
operand * sub(operand * op1,operand * op2)//FUNCTION FOR SUBTRACTION OPERATION
{
    //OP1 IS THE GREATER OPERAND
    Dlist * temp;
    operand * res = malloc(sizeof(operand));
    if(!res) return NULL;
    res->head = NULL,res->tail = NULL;
    char digit1,digit2,carry = 0,sub;
    while(op1->tail || op2->tail )//LOOP RUNS TILL OP1 AND OP2 TAIL REACHES NULL
    {
       
        if(op2->tail != NULL && op1->tail == NULL) return NULL;//IF GREATER OPERAND REACHES NULL BEORE THE OTHER RETURN NULL

        //OBTAINING DIGITS FROM OP1 AND OP2        
        if(op1->tail == NULL)
        {
            digit1 = 0;
        }
        else
        {
            digit1 = op1->tail->digit;
            
        }
        if(op2->tail == NULL)
        {
            digit2 = 0;
        }
        else{
            digit2 = op2->tail->digit;
        }
        //NO NEXT DIGIT AND 2ND DIGIT IS GREATER RETURN NULL
        if(op1->tail->prev == NULL  && ((digit1 - carry) < digit2)) return NULL;
        
        //PERFORMS SUBTRACTION
        if(digit1 - carry < digit2)
        {
            
            digit1 = 10 + digit1;
            sub = digit1 - digit2 - carry;
            
            carry = 1;
        }
        else
        {
            sub = digit1 - digit2 - carry; 
            carry = 0;
            
        }
        
        
        //CREATES NEW NODE FOR RESULT
        Dlist * new_node = malloc(sizeof(Dlist));
        if(!new_node) return NULL;
        new_node->prev = NULL;
        new_node->next = NULL;
        new_node->digit = sub;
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
            free(temp);
            
        }
        

        if(op2->tail)
        {
            temp = op2->tail;
            op2->tail = op2->tail->prev;
            free(temp);
            
        }
        
    }

    return rem_zero(res);//REMOVE LEADING ZEROS
}

operand * rem_zero(operand * res)//REMOVES LEADING ZEROS EXCEPT IF THE LAST NODE IS ZERO
{
    Dlist * temp = res->head;
    while(temp!=NULL && temp->digit == 0 && temp->next != NULL)
    {
        Dlist * t_free;
        t_free = temp;
        temp = temp->next;
        free(t_free);
    }

    res->head = temp;
    if (res->head)
        res->head->prev = NULL;
    return res;
}
