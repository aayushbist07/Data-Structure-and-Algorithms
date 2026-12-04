#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node* next;
} Node;

// structure to represent stack
typedef struct Stack {
    Node* top;
} Stack;

int isEmpty(Node* top)
{
    return top == NULL;
}

void push(Node** top, int data)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;

    // maintain the circular link
    if (*top == NULL)
    {
        newNode->next = newNode;
    }
    else
    {
        // always to the first node
        newNode->next = (*top)->next;

        // update circular link
        (*top)->next = newNode;
    }

    // update the top pointer
    *top = newNode;
}

int pop(Node** top)
{
    if (isEmpty(*top))
    {
        printf("Stack is empty. \n");
        return -1;
    }

    Node* topNode = *top;
    int value = topNode->data;

    if ((*top)->next == *top)
    {
        *top = NULL;
    }
    else
    {
        Node* current = (*top)->next;

        while (current->next != *top)
        {
            current = current->next;
        }

        current->next = (*top)->next;
        *top = current;
    }

    free(topNode);
    return value;
}

int peek(Node* top)
{
    if (isEmpty(top))
    {
        printf("Stack is empty. \n");
        return -1;
    }

    return top->data;
}

void display2(Node* top)
{
    if (isEmpty(top))
    {
        printf("Stack is empty. \n");
        return;
    }

    Node* current = top->next;

    printf("Node \t -> \t Next Node\n");

    do
    {
        printf("%d \t -> \t %d \n", current->data, current->next->data);
        current = current->next;
    }
    while (current != top->next);

    printf("\n");
}

int main()
{
    Node* top = NULL; // initialize the top pointer

    push(&top, 10);
    push(&top, 20);
    push(&top, 30);
    push(&top, 40);
    push(&top, 50);

    printf("Stack Elements: \n");
    display2(top);

    printf("Popped element : %d \n", pop(&top));

    printf("Top element: %d \n", peek(top));

    printf("Stack elements after pop:");
    display2(top);

    return 0;
}