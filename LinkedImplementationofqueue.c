#include <stdio.h>
#include <stdlib.h>
// node with info and next node pointer
typedef struct Node {
int info;
struct Node* nextNode;
} Node;
// linked queue with front and rear
typedef struct Queue {
Node* front;
Node* rear;
int size;
} Queue;
int isEmpty(Queue* q) {
return q->front == NULL;
}
int getSize(Queue* q) {
return q->size;
}
void enqueue(Queue* q, int data) {
Node* newNode = (Node*)malloc(sizeof(Node));
newNode->info = data;
newNode->nextNode = NULL;
if (q->rear == NULL) {
q->front = q->rear = newNode;
} else {
q->rear->nextNode = newNode;
q->rear = newNode;
}
q->size++;
}
int dequeue(Queue* q) {
if (isEmpty(q)) {
printf("Queue is empty. Cannot dequeue.\n");
return -1;
}
Node* temp = q->front;
int value = temp->info;
q->front = q->front->nextNode;
if (q->front == NULL) { q->rear = NULL; }
free(temp);
q->size--;
return value;
}
int peek(Queue* q) {
if (isEmpty(q)) {
printf("Queue is empty. Cannot peek.\n");
return -1;
}
return q->front->info;
}
int main() {
// create a new queue
Queue* q = (Queue*)malloc(sizeof(Queue));
q->front = q->rear = NULL;
q->size = 0;
// perform queue operations
enqueue(q, 10);enqueue(q, 20); enqueue(q, 30);
printf("Dequeued dequeue(q): %d\n", dequeue(q));
printf("Front element peek(q): %d\n", peek(q));
printf("Queue size getSize(q): %d\n", getSize(q));
dequeue(q); dequeue(q); dequeue(q); // what will be output?
// variate the loop running steps from 10 , 20, etc.
for (int i=0; i<1000; i++) {
enqueue(q, i);

printf("Queue size getSize(q): %d\n", getSize(q));
printf("Dequeued dequeue(q): %d\n", dequeue(q));
printf("Dequeued dequeue(q): %d\n", dequeue(q));
printf("Dequeued dequeue(q): %d\n", dequeue(q));
return 0;
}
}