#include "operations.h"
#include "add.h"
#include "sub.h"
#include "mult.h"
#include "div.h"
//MACROS FOR PRE OPERATION CHECKS
#define IS_NEG(x) (x[0] == '-')
#define IS_ZERO(x) (strcmp(x,"0") == 0) || (strcmp(x,"-0") == 0) || (strcmp(x,"+0") == 0)
#define IS_ONE(x)  (strcmp(x,"1") == 0)
#define IS_MONE(x)  (strcmp(x,"-1") == 0)
op validate_in(int argc,char * argv[])//VALIDATE INPUT FROM USER
{
    
    if(argc < 4)
    {
        printf("\nError:Invalid number of arguments!");
        return op_fail;
    }
    if(!((strcmp(argv[2],"+") == 0) || (strcmp(argv[2],"-") == 0) || (strcmp(argv[2],"X") == 0) || (strcmp(argv[2],"/") == 0) ))
    {
        printf("\nError:Invalid operator");
        return op_fail;
    }
    return op_success;
}
op pre_op(const char *op1, const char *op, const char *op2)//PRE OPERATION CHECKS FOR SET OUTPUTS
{
    
    if (strcmp(op, "+") == 0)
    {
        if (IS_ZERO(op1)) { printf("\nSum is : %s", op2); return op_success; }
        if (IS_ZERO(op2)) { printf("\nSum is : %s", op1); return op_success; }
    }

   
    else if (strcmp(op, "-") == 0)
    {
        if (IS_ZERO(op2)) { printf("\nDifference is : %s", op1); return op_success; }

        if (IS_ZERO(op1))
        {
            printf("\nDifference is : %s%s",
                   IS_NEG(op2) ? "" : "-",
                   IS_NEG(op2) ? op2 + 1 : op2);
            return op_success;
        }
    }

    else if (strcmp(op, "X") == 0)
    {
        if (IS_ZERO(op1) || IS_ZERO(op2))
        {
            printf("\nProduct is : 0");
            return op_success;
        }

        if (IS_ONE(op1))  { printf("\nProduct is : %s", op2); return op_success; }
        if (IS_ONE(op2))  { printf("\nProduct is : %s", op1); return op_success; }

        if (IS_MONE(op1))
        {
            printf("\nProduct is : %s%s",
                   IS_NEG(op2) ? "" : "-",
                   IS_NEG(op2) ? op2 + 1 : op2);
            return op_success;
        }

        if (IS_MONE(op2))
        {
            printf("\nProduct is : %s%s",
                   IS_NEG(op1) ? "" : "-",
                   IS_NEG(op1) ? op1 + 1 : op1);
            return op_success;
        }
    }

    else if (strcmp(op, "/") == 0)
    {
        if (IS_ZERO(op2))
        {
            printf("\nQuotient is invalid");
            return op_success;
        }

        if (IS_ZERO(op1))
        {
            printf("\nQuotient is : 0");
            return op_success;
        }

        if (IS_ONE(op2))  { printf("\nQuotient is : %s", op1); return op_success; }
        if (IS_MONE(op2)) { printf("\nQuotient is : -%s", op1); return op_success; }
    }

    return op_fail;
}


char get_sign(const char *s)//GET SIGN OF THE OPERANDS
{
    if (*s == '-') return '-';
    return '+';
}

const char *abs_str(const char *s)//GET THE STRING WITHOUT THEIR SIGNS
{
    if (*s == '+' || *s == '-') return s + 1;
    return s;
}


int cmp_mag(const char *a, const char *b)//COMPARE MAGNITUDE OF STRING WITHOUT THEIR SIGNS
{
    a = abs_str(a);
    b = abs_str(b);

    int la = strlen(a);
    int lb = strlen(b);

    if (la != lb)
        return la - lb;

    return strcmp(a, b);
}



op operation_order(const char *operand1,const char *op,const char *operand2)//OPERATION FUNCTION WHICH CALLS THE RESPECTIVE OPERATION B/W OPERANDS
{
    char ope = op[0],sign = 0;
    char s1 = get_sign(operand1);
    char s2 = get_sign(operand2);
    operand op1,op2,*res;
    create_operand(&op1,operand1);
    create_operand(&op2,operand2);
    if(ope == '-')//CHECKING IF A OPERATION CHANGE  IS REQUIRED FOR '-' OPERATION.
    {
        if (s1 == '+' && s2 == '-')
        {
           
            ope = '+';
            s2 ='+';
            
        }
        else if(s1 == '-' && s2 == '-')
        {
            ope = '-';
            s2 = '+';
            
        }
    }
    else if(ope == '+')//CHECKING IF A OPERATION CHANGE  IS REQUIRED FOR '+' OPERATION.
    {
        if(s1 == '-' && s2 == '-')
        {
            ope = '+';
        }
        else if(s1 == '-' || s2 == '-')
        {
            ope = '-';
        }
    }
    switch(ope)//CALLS RESPECTIVE OPERATION ON BASIS OF THE OPERAND SIZE AND SIGNS ,THEN PRINTS THE RESULT
    {
        case '+':
        {
            if(cmp_mag(operand1,operand2) > 0)
            {
                
                res = add(&op1,&op2);
                printf("Sum is %c",s1);
                print_list(res);


            }
            else
            {
                printf("Sum is %c",s2);
                res = add(&op2,&op1);
                print_list(res);
                
            }
           break; 
        }
        case '-':
        {
            if(cmp_mag(operand1,operand2) > 0)
            {
                
                res = sub(&op1,&op2);
                printf("Difference is %c",s1);
                print_list(res);


            }
            else
            {
                printf("Difference is %c",s2);
                res = sub(&op2,&op1);
                print_list(res);
                
            }
           break; 
        }
        case 'X':
        {
            if((s1 == '-' && s2 == '-') || (s1 == '+' && s2 == '+') )
            {
                
                res = multiply(&op1,&op2);
                printf("Product is +");
                print_list(res);


            }
            else
            {
                
                res = multiply(&op1,&op2);
                printf("Product is -");
                print_list(res);
                
            }
           break; 
        }
        case '/':
        {
            if((s1 == '-' && s2 == '-') || (s1 == '+' && s2 == '+') )
            {
                
                res = division(&op1,&op2);
                printf("Quotient is +");
                print_list(res);


            }
            else
            {
                
                res = division(&op1,&op2);
                printf("Quotient is -");
                print_list(res);
                
            }
           break; 
        }
        default:
            return op_fail;

    }
    return op_success;

}

op create_operand(operand * op,const char* operands)//IT IS USED CREATE A LINKED LIST OPERAND FROM STRING
{
    int i = 0;
    if(operands[i] < '0' || operands[i] > '9')//IGNORING THE SIGNS
        i = 1;

    op->head = NULL,op->tail = NULL;
    
    while(operands[i])
    {
        Dlist * new_node = malloc(sizeof(Dlist));
        if(!new_node) return op_fail;
        
        new_node->prev = NULL;
        new_node->next = NULL;
        new_node->digit = operands[i] - '0';
        
        if(op->head == NULL)
        {
            
            op->head = new_node;
            op->tail = new_node;
        }
        else{

            op->tail->next = new_node;
            new_node->prev = op->tail;
            op->tail = new_node;

        }

        i++;
    }
    return op_success;
}
op print_list(operand * op)//IT IS USED TO PRINT THE OUTPUT LINKED LIST
{
    Dlist * temp = op->head;
    
    while(temp)
    {
        
        
        printf("%d",temp->digit);
        temp = temp->next;
    }
    
    return op_success;
}