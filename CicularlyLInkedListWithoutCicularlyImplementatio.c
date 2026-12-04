#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Structure to represent stack
typedef struct Stack {
    Node* top;
} Stack;

int isEmpty(Node* top) {
    return top == NULL;
}

void push(struct Node** top, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->next = *top;
    *top = newNode;
}

int pop(struct Node** top) {
    if (*top == NULL) {
        printf("Stack underflow\n");
        return -1;
    }

    int popped = (*top)->data;
    struct Node* temp = *top;
    *top = (*top)->next;
    free(temp);

    return popped;
}

int peek(Node* top) {
    if (isEmpty(top)) {
        printf("Stack is empty.\n");
        return -1;
    }

    return top->data;
}

void display(Node* top) {
    if (isEmpty(top)) {
        printf("Stack is empty.\n");
        return;
    }

    Node* current = top;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

void display2(Node* top) {
    if (isEmpty(top)) {
        printf("Stack is empty.\n");
        return;
    }

    Node* current = top;

    printf("Node \t-> \t Next Node\n");

    while (current->next != NULL) {
        printf("%d \t->\t %d\n",
               current->data,
               current->next->data);
        current = current->next;
    }

    printf("%d \t->\t NULL\n", current->data);
}

int main() {
    Node* top = NULL;

    push(&top, 10);
    push(&top, 20);
    push(&top, 30);
    push(&top, 40);
    push(&top, 50);

    printf("Stack elements: \n");
    display(top);

    printf("Popped element: %d\n", pop(&top));

    printf("Top element: %d\n", peek(top));

    printf("Stack elements after pop: ");
    display(top);

    return 0;
}