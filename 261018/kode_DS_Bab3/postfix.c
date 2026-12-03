#include <stdio.h>
#include <string.h>

#define MAX_STACK_SIZE 100    /* maximum stack size */
#define MAX_EXPR_SIZE 100     /* max size of expression */

typedef enum { lparen, rparen, plus, minus, times, divide,
               mod, eos, operand } precedence;

int stack[MAX_STACK_SIZE];    /* global stack */
char expr[MAX_EXPR_SIZE];     /* input string */

void add(int *top, int item) { stack[++*top] = item; }
int delete(int *top) { return stack[(*top)--]; }

precedence get_token(char *symbol, int *n) {
    /* get the next token; symbol is the character representation,
       the token type is returned as an enumerated value */
    *symbol = expr[(*n)++];
    switch (*symbol) {
        case '(' : return lparen;
        case ')' : return rparen;
        case '+' : return plus;
        case '-' : return minus;
        case '/' : return divide;
        case '*' : return times;
        case '%' : return mod;
        case '\0': return eos;      /* di slide: ' ' */
        default  : return operand;  /* tanpa cek error */
    }
}

int eval(void) {
    /* evaluate a postfix expression, expr (global variable).
       '\0' is the end of the expression.
       Operands are single character digits */
    precedence token;
    char symbol;
    int op1, op2;
    int n = 0;                /* counter for the expression string */
    int top = -1;
    token = get_token(&symbol, &n);
    while (token != eos) {
        if (token == operand)
            add(&top, symbol - '0');     /* stack insert */
        else {
            /* remove two operands, perform operation,
               and return result to the stack */
            op2 = delete(&top);          /* stack delete */
            op1 = delete(&top);
            switch (token) {
                case plus:   add(&top, op1 + op2); break;
                case minus:  add(&top, op1 - op2); break;
                case times:  add(&top, op1 * op2); break;
                case divide: add(&top, op1 / op2); break;
                case mod:    add(&top, op1 % op2); break;
                default: break;
            }
        }
        token = get_token(&symbol, &n);
    }
    return delete(&top);      /* return result */
}

#ifndef NOMAIN
int main(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        strncpy(expr, argv[i], MAX_EXPR_SIZE - 1);
        expr[MAX_EXPR_SIZE - 1] = '\0';
        printf("%s = %d\n", argv[i], eval());
    }
    return 0;
}
#endif
