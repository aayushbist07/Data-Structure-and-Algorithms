// Write a program to implement the Conversion of infix expression to Postfix.
#include <stdio.h>
char stack[100];
int top = -1;
// Push function
void push(char ch)
{
    top++;
    stack[top] = ch;
}
// Pop function
char pop()
{
    char ch = stack[top];
    top--;
    return ch;
}
// Precedence function
int precedence(char ch)
{
    if (ch == '^')
        return 3;
    else if (ch == '*' || ch == '/')
        return 2;
    else if (ch == '+' || ch == '-')
        return 1;
    else
        return 0;
}
int main()
{
    char infix[100], postfix[100];
    int i, j = 0;
    printf("Enter infix expression: ");
    scanf("%99s", infix);
    for (i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];
        // If operand
        if ((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9'))
        {
            postfix[j] = ch;
            j++;
        }
        // If opening bracket
        else if (ch == '(')
        {
            push(ch);
        }
        // If closing bracket
        else if (ch == ')')
        {
            while (top != -1 && stack[top] != '(')
            {
                postfix[j] = pop();
                j++;
            }
            if (top != -1)
                pop();
        }
        // If operator
        else
        {
            while (top != -1 && stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(ch) ||
                    (precedence(stack[top]) == precedence(ch) && ch != '^')))
            {
                postfix[j] = pop();
                j++;
            }
            push(ch);
        }
    }
    // Pop remaining operators
    while (top != -1)
    {
        postfix[j] = pop();
        j++;
    }
    postfix[j] = '\0';
    printf("Postfix expression: %s\n", postfix);
    return 0;
}
