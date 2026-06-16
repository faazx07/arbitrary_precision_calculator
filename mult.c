#include "mult.h"
#include "add.h"
operand * multiply(operand * op1,operand * op2)//FUNCTION FOR MULTIPLICATION OPERATION
{
    operand * res1,*res2,*count;//REQUIRED VARIABLES
    res1 = create_zero_m();
    count = malloc(sizeof(operand));
    count->head = NULL;
    count->tail = NULL;

    
    char carry = 0,mul = 0;

    Dlist * t1,*t2;
    t1 = op1->tail;
    t2 = op2->tail;
   
    while(t2)//LOOPS TILL LESSER OPERAND TAIL REACHES NULL
    {
        
        res2 = malloc(sizeof(operand));
        if(!res2) return NULL;
        res2->head = res2 ->tail = NULL;
        carry = 0;
        t1 = op1->tail;//RESETS TAIL OF OP1 BACK AFTER EACH ITERATION

        while(t1 || carry)//LOOPS TILL OPERAND1 TAIL REACHES NULL AND THERE IS NO CARRY
        {
            
            char digit1,digit2 = t2->digit;

            if(t1 == NULL) digit1 = 0;
            else digit1 = t1->digit;

            
            //PERFORMS MULTIPLICATION
            mul = digit1 * digit2 + carry;
            carry = mul/10;
            mul = mul%10;

            Dlist * new_node  = malloc(sizeof(Dlist));
            if(!new_node) return NULL;

            //STORES THE RESULT IN NEW NODE
            new_node->digit = mul;
            new_node->next = NULL;
            new_node->prev = NULL;

            if(res2->head == NULL)//FOR FIRST NODE
            {
                res2->head = new_node;
                res2->tail = new_node;
            }
            else{

                new_node->next = res2->head;
                res2->head->prev = new_node;
                res2->head = new_node;
            }
            if(t1)//FOR ITERATION WHEN CARRY IS PRESENT AND T1 REACHES NULL
            t1 = t1->prev;
        }
        
        res1 = add(res1,add_zero_c(res2,count));//ADD ZEROS AFTER COMPLETING EACH CYCLE OF MULTIPLICATION
        free(res2);
        if(t2)
        t2 = t2->prev;
        count = add_one(count,1);//ADDS ONE NODE TO THE LINKED LIST COUNT
        
    }
    delete_list_m(count);//DELETES THE COUNT LIST AFTER FREEING NODES
    return res1;

}
operand * add_one(operand * op,int n)//ADDS ONE NODE TO A LINKED LIST
{
    
    for(int i = 0 ; i < n ; i++)
    {
        Dlist * new_node = malloc(sizeof(Dlist));

        new_node->digit = 0;
        new_node->next = NULL;
        if(op->head == NULL)
        {
            new_node->prev = NULL;
            op->head = new_node;
            op->tail = new_node;
        }
        else
        {
            new_node->prev = op->tail;
            op->tail->next = new_node;
            op->tail = new_node;         
        }


    }

    return op;
}
operand * add_zero_c(operand * op,operand * n)//ADDS NUMBER OF NODES DEPENDING UPON THE LENGTH OF ANOTHER LINKED LIST(COUNT)
{
    Dlist * temp = n->head;
    while(temp)
    {
        Dlist * new_node = malloc(sizeof(Dlist));
        new_node->digit = 0;
        new_node->next = NULL;
        new_node->prev = op->tail;
        op->tail->next = new_node;
        op->tail = new_node;
        temp = temp->next;
    }

    return op;
}
operand * create_zero_m(void)//CREATES A LINKED LIST WITH A NODE WITH VALUE 0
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
op delete_list_m(operand * res)//DELETES THE LINKED LIST AFTER PROPER FREEING OF NODES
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