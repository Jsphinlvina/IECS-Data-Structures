#include <stdio.h>
#include <string.h>

#define MAX_STACK_SIZE 100
#define MAX_EXPR_SIZE 100

typedef enum { lparen, rparen, plus, minus, times, divide,
               mod, eos, operand } precedence;

/*                  (   )  +  -  *  /  %  eos */
static int isp[] = { 0, 19, 12, 12, 13, 13, 13, 0 };  /* in-stack  */
static int icp[] = { 20, 19, 12, 12, 13, 13, 13, 0 };  /* incoming  */

precedence stack[MAX_STACK_SIZE];
char expr[MAX_EXPR_SIZE];

void add(int *top, precedence item) { stack[++*top] = item; }
precedence delete(int *top) { return stack[(*top)--]; }

precedence get_token(char *symbol, int *n) {
    *symbol = expr[(*n)++];
    switch (*symbol) {
        case '(' : return lparen;
        case ')' : return rparen;
        case '+' : return plus;
        case '-' : return minus;
        case '/' : return divide;
        case '*' : return times;
        case '%' : return mod;
        case '\0': return eos;
        default  : return operand;
    }
}

void print_token(precedence token) {
    switch (token) {
        case plus:   printf("+"); break;
        case minus:  printf("-"); break;
        case times:  printf("*"); break;
        case divide: printf("/"); break;
        case mod:    printf("%%"); break;
        default: break;
    }
}

void postfix(void) {
    /* output the postfix of the expression. The expression string,
       the stack, and top are global */
    char symbol;
    precedence token;
    int n = 0;
    int top = 0;              /* place eos on stack */
    stack[0] = eos;
    for (token = get_token(&symbol, &n); token != eos;
                                         token = get_token(&symbol, &n)) {
        if (token == operand)
            printf("%c", symbol);
        else if (token == rparen) {
            /* unstack tokens until left parenthesis */
            while (stack[top] != lparen)
                print_token(delete(&top));
            delete(&top);     /* discard the left parenthesis */
        }
        else {
            /* remove and print symbols whose isp is greater
               than or equal to the current token's icp */
            while (isp[stack[top]] >= icp[token])
                print_token(delete(&top));
            add(&top, token);
        }
    }
    while ((token = delete(&top)) != eos)
        print_token(token);
    printf("\n");
}

int main(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        strncpy(expr, argv[i], MAX_EXPR_SIZE - 1);
        expr[MAX_EXPR_SIZE - 1] = '\0';
        printf("%s  ->  ", argv[i]);
        postfix();
    }
    return 0;
}
