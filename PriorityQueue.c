
#include <stdio.h>

#define MAX_SIZE 10

typedef struct {
    int data;
    int priority;
} Element;

typedef struct {
    Element elements[MAX_SIZE];
    int size;
} PriorityQueue;

// Initialize queue
void initializeQueue(PriorityQueue *pq)
{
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
    int i;

    if (isFull(pq))
    {
        printf("Queue is full!\n");
        return;
    }

    for (i = pq->size - 1; i >= 0; i--)
    {
        if (pq->elements[i].priority > priority)
        {
            pq->elements[i + 1] = pq->elements[i];
        }
        else
        {
            break;
        }
    }

    pq->elements[i + 1].data = value;
    pq->elements[i + 1].priority = priority;

    pq->size++;

    printf("Inserted %d with priority %d\n", value, priority);
}

// Remove highest priority element
int dequeue(PriorityQueue *pq)
{
    int value;
    int i;

    if (isEmpty(pq))
    {
        printf("Queue is empty!\n");
        return -1;
    }

    value = pq->elements[0].data;

    for (i = 1; i < pq->size; i++)
    {
        pq->elements[i - 1] = pq->elements[i];
    }

    pq->size--;

    printf("Removed: %d\n", value);

    return value;
}

// Display queue
void display(PriorityQueue *pq)
{
    int i;

    if (isEmpty(pq))
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nPriority Queue:\n");

    for (i = 0; i < pq->size; i++)
    {
        printf("Value: %d  Priority: %d\n",
               pq->elements[i].data,
               pq->elements[i].priority);
    }
}

int main()
{
    PriorityQueue pq;

    initializeQueue(&pq);

    enqueue(&pq, 10, 2);
    enqueue(&pq, 20, 1);
    enqueue(&pq, 30, 3);

    display(&pq);

    dequeue(&pq);

    display(&pq);

    enqueue(&pq, 40, 0);

    display(&pq);

    return 0;
}
