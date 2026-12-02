// Implement the circular queue
#include <stdio.h>

#define MAX_SIZE 5

typedef struct {
    int data;
    int priority;
} Element;

typedef struct {
    Element elements[MAX_SIZE];
    int front;
    int size;
} PriorityQueue;

// Initialize queue
void initializeQueue(PriorityQueue *pq)
{
    pq->front = 0;
    pq->size = 0;
}

// Check if queue is empty
int isEmpty(PriorityQueue *pq)
{
    return pq->size == 0;
}

// Check if queue is full
int isFull(PriorityQueue *pq)
{
    return pq->size == MAX_SIZE;
}

// Insert element according to priority
void enqueue(PriorityQueue *pq, int value, int priority)
{
    int i, position = pq->size;

    if (isFull(pq))
    {
        printf("Queue is full!\n");
        return;
    }

    // Find the correct position
    for (i = 0; i < pq->size; i++)
    {
        int index = (pq->front + i) % MAX_SIZE;

        if (pq->elements[index].priority > priority)
        {
            position = i;
            break;
        }
    }

    // Shift elements to make space
    for (i = pq->size; i > position; i--)
    {
        int current = (pq->front + i) % MAX_SIZE;
        int previous = (pq->front + i - 1) % MAX_SIZE;

        pq->elements[current] = pq->elements[previous];
    }

    // Insert new element
    int index = (pq->front + position) % MAX_SIZE;

    pq->elements[index].data = value;
    pq->elements[index].priority = priority;

    pq->size++;

    printf("Inserted %d with priority %d\n", value, priority);
}

// Remove highest priority element
void dequeue(PriorityQueue *pq)
{
    if (isEmpty(pq))
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("Removed: %d\n", pq->elements[pq->front].data);

    // Move front circularly
    pq->front = (pq->front + 1) % MAX_SIZE;

    pq->size--;
}

// Display queue
void display(PriorityQueue *pq)
{
    int i, index;

    if (isEmpty(pq))
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nCircular Priority Queue:\n");

    for (i = 0; i < pq->size; i++)
    {
        index = (pq->front + i) % MAX_SIZE;

        printf("Value: %d  Priority: %d\n",
               pq->elements[index].data,
               pq->elements[index].priority);
    }
}

int main()
{
    PriorityQueue pq;

    initializeQueue(&pq);

    enqueue(&pq, 10, 2);
    enqueue(&pq, 20, 1);
    enqueue(&pq, 30, 3);
    enqueue(&pq, 40, 0);

    display(&pq);

    dequeue(&pq);

    display(&pq);

    enqueue(&pq, 50, 2);

    display(&pq);

    return 0;
}
