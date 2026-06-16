#include <stdio.h>
#include "data.h"
#include "operations.h"

int main(int argc,char * argv[])
{
    if(validate_in(argc,argv) == op_fail) return op_fail;
    
    if(pre_op(argv[1],argv[2],argv[3]) == op_success)
    {
        return 1;
    }
    if(operation_order(argv[1],argv[2],argv[3]) == op_fail)
    {
        printf("\nError perfoming operation");
        return op_fail;
    }
    return op_success;

}