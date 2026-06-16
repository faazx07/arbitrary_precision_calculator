#include "sub.h"
#include "add.h"
#include "div.h"
operand * division(operand * op1,operand * op2)//DIVISION FUNCTION
{
    operand * Quo,*Sub,*One,*div; // REQUIRED VARIABLES

    Sub = create_copy(op1);//COPY OP1 FOR OPERATION
    Quo = create_zero();//CREATE EMPTY LINKED LIST TO STORE QUOTIENT
    
    //USING SUB TO DO DIVISION,SUB RETURNS NULL WHEN OP1<OP2
    //IT STOPS WHEN SUB IS ZERO OR SUB RETURNS NULL
    while(Sub != NULL && Sub->head->digit != 0)
    {
        
        
        operand * temp1;
        temp1 = Sub;
        div = create_copy(op2);
        Sub = sub(Sub,div);

        //INDUVIDUAL NODES ARE FREED IN ADD AND SUB FUNCTIONS

        free(div);
        free(temp1);
        if(!Sub)
        {
            return Quo;
        }

        One = create_one();
        temp1 = Quo;
        Quo = add(Quo,One);
        
        free(One);
        
        free(temp1);


    }

 if(Sub)
    delete_list(Sub);//DELETE SUB AFTER OPERATION
   
    return Quo;
}
operand * create_one(void)//CREATES A LINKED LIST WITH VALUE ONE FOR ADDITION
{
    operand * one = malloc(sizeof(operand));
    if(!one) return NULL;

    Dlist * node_one = malloc(sizeof(Dlist));

    if(!node_one) return NULL;

    node_one->digit = 1;
    node_one->prev = NULL;
    node_one->next = NULL;
    
    one->head = node_one;
    one->tail = node_one;

    return one;
}
operand * create_zero(void)//CREATES A LINKED LIST WITH VALUE ZERO FOR STARTING VALUE
{
    operand * zero = malloc(sizeof(operand));
    if(!zero) return NULL;

    Dlist * node_zero = malloc(sizeof(Dlist));

    if(!node_zero) return NULL;

    node_zero->digit = 0;
    node_zero->prev = NULL;
    node_zero->next = NULL;
    
    zero->head = node_zero;
    zero->tail = node_zero;

    return zero;
}
op delete_list(operand * res)//DELETE THE LINKED LIST AFTER FREEING THE NODES
{

    while(res->head)
    {
        Dlist * temp = res->head;
        res->head = res->head->next;
        free(temp);
    }
    free(res);
    return op_success;
}
operand * create_copy(operand * op)//CREATES A COPY OF OPERAND FOR DOING OPERATION
{
    operand * new_op = malloc(sizeof(operand));
    if (!new_op) return NULL;  

    Dlist * temp = op->head;
    new_op->head = NULL;
    new_op->tail = NULL;
    
    while(temp)
    {
        Dlist * new_node = malloc(sizeof(Dlist));
        if (!new_node) {
            return NULL;
        }
        
        new_node->digit = temp->digit;
        new_node->next = NULL;
        new_node->prev = NULL;
        
        if(new_op->head == NULL)  
        {
            new_op->head = new_node;
            new_op->tail = new_node;
        }
        else  
        {
            new_node->prev = new_op->tail;     
            new_op->tail->next = new_node;
            new_op->tail = new_node;
        }
        temp = temp->next;
    }
    
    return new_op;  
}