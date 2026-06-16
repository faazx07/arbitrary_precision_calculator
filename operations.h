#include "data.h"
op validate_in(int argc,char * argv[]);
op create_operand(operand * op,const char* operands);
op print_list(operand * op);
char get_sign(const char *s);
const char *abs_str(const char *s);
int cmp_mag(const char *a, const char *b);
op operation_order(const char* operand1,const char* operator,const char* operand2);
op pre_op(const char * operand1,const char * operator,const char* operand2);