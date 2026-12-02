//Implement the Min-Heap Circular Priority Queue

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

// Get the actual array index
int getIndex(PriorityQueue *pq, int i)
{
    return (pq->front + i) % MAX_SIZE;
}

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

// Insert element into min heap
void enqueue(PriorityQueue *pq, int value, int priority)
{
    int i, parent;
    Element temp;

    if (isFull(pq))
    {
        printf("Queue is full!\n");
        return;
    }

    i = pq->size;

    pq->elements[getIndex(pq, i)].data = value;
    pq->elements[getIndex(pq, i)].priority = priority;

    // Move element upward
    while (i > 0)
    {
        parent = (i - 1) / 2;

        if (pq->elements[getIndex(pq, i)].priority <
            pq->elements[getIndex(pq, parent)].priority)
        {
            temp = pq->elements[getIndex(pq, i)];
            pq->elements[getIndex(pq, i)] =
                pq->elements[getIndex(pq, parent)];
            pq->elements[getIndex(pq, parent)] = temp;

            i = parent;
        }
        else
        {
            break;
        }
    }

    pq->size++;

    printf("Inserted %d with priority %d\n", value, priority);
}

// Remove element with smallest priority
void dequeue(PriorityQueue *pq)
{
    int i, left, right, smallest;
    Element temp;

    if (isEmpty(pq))
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("Removed: %d\n",
           pq->elements[getIndex(pq, 0)].data);

    // Move last element to root
    pq->size--;

    if (pq->size == 0)
        return;

    pq->elements[getIndex(pq, 0)] =
        pq->elements[getIndex(pq, pq->size)];

    // Move element downward
    i = 0;

    while (1)
    {
        left = 2 * i + 1;
        right = 2 * i + 2;
        smallest = i;

        if (left < pq->size &&
            pq->elements[getIndex(pq, left)].priority <
            pq->elements[getIndex(pq, smallest)].priority)
        {
            smallest = left;
        }

        if (right < pq->size &&
            pq->elements[getIndex(pq, right)].priority <
            pq->elements[getIndex(pq, smallest)].priority)
        {
            smallest = right;
        }

        if (smallest != i)
        {
            temp = pq->elements[getIndex(pq, i)];
            pq->elements[getIndex(pq, i)] =
                pq->elements[getIndex(pq, smallest)];
            pq->elements[getIndex(pq, smallest)] = temp;

            i = smallest;
        }
        else
        {
            break;
        }
    }
}

// Display heap
void display(PriorityQueue *pq)
{
    int i;

    if (isEmpty(pq))
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nMin-Heap Priority Queue:\n");

    for (i = 0; i < pq->size; i++)
    {
        printf("Value: %d  Priority: %d\n",
               pq->elements[getIndex(pq, i)].data,
               pq->elements[getIndex(pq, i)].priority);
    }
}

int main()
{
    PriorityQueue pq;

    initializeQueue(&pq);

    enqueue(&pq, 10, 3);
    enqueue(&pq, 20, 1);
    enqueue(&pq, 30, 2);
    enqueue(&pq, 40, 0);

    display(&pq);

    dequeue(&pq);

    display(&pq);

    return 0;
}
