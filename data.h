#ifndef DATA
#define DATA
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef int data;
typedef struct Dlist {

    data digit;
    struct Dlist *next ;
    struct Dlist * prev;
}Dlist;

typedef struct operand {

    Dlist * head;
    Dlist * tail;
}operand;

typedef enum operations{

    op_fail,
    op_success,
    op_invalid,
    op_unsupported
}op;
#endif