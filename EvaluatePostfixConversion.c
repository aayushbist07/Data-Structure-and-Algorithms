// Evaluate the converted postfix expression.
#include <stdio.h>
#include <ctype.h>
int stack[100];
int top = -1;
void push(int value)
{
    top++;
    stack[top] = value;
}
int pop()
{
    int value = stack[top];
    top--;
    return value;
}
int evaluatePostfix(char postfix[])
{
    int i;
    int a, b;
    for (i = 0; postfix[i] != '\0'; i++)
    {
        if (isdigit(postfix[i]))
        {
            push(postfix[i] - '0');
        }
        else
        {
            b = pop();
            a = pop();

            switch (postfix[i])
            {
            case '+':
                push(a + b);
                break;

            case '-':
                push(a - b);
                break;

            case '*':
                push(a * b);
                break;

            case '/':
                push(a / b);
                break;
            }
        }
    }
    return pop();
}
int main()
{
    char postfix[100];
    int result;
    printf("Enter a postfix expression: ");
    scanf("%s", postfix);
    result = evaluatePostfix(postfix);
    printf("Result = %d\n", result);
    return 0;
}
