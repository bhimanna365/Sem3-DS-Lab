#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Element
{
    int data;
    int priority;
};

struct Queue
{
    int *arr;                  /* Circular queue array */
    struct Element *pq;       /* Priority queue array */
    int front, rear, count;
    int capacity;
};

/* Allocate memory for both queue representations */
int createQueue(struct Queue *q, int n)
{
    q->arr = (int *)malloc(n * sizeof(int));
    q->pq = (struct Element *)malloc(n * sizeof(struct Element));

    if (q->arr == NULL || q->pq == NULL)
    {
        free(q->arr);
        free(q->pq);
        return 0;
    }

    q->capacity = n;
    q->front = 0;
    q->rear = -1;
    q->count = 0;
    return 1;
}

/* Circular Queue insertion */
void circularInsert(struct Queue *q, int value)
{
    if (q->count == q->capacity)
    {
        printf("Circular Queue is full.\n");
        return;
    }

    q->rear = (q->rear + 1) % q->capacity;
    q->arr[q->rear] = value;
    q->count++;
    printf("Inserted: %d\n", value);
}

/* Circular Queue deletion */
void circularDelete(struct Queue *q)
{
    if (q->count == 0)
    {
        printf("Circular Queue is empty.\n");
        return;
    }

    printf("Deleted: %d\n", q->arr[q->front]);
    q->front = (q->front + 1) % q->capacity;
    q->count--;

    if (q->count == 0)
    {
        q->front = 0;
        q->rear = -1;
    }
}

/* Display Circular Queue */
void displayCircular(struct Queue *q)
{
    int i, index;

    if (q->count == 0)
    {
        printf("Circular Queue is empty.\n");
        return;
    }

    printf("Circular Queue: ");
    for (i = 0; i < q->count; i++)
    {
        index = (q->front + i) % q->capacity;
        printf("%d ", q->arr[index]);
    }
    printf("\n");
}

/* Insert in Priority Queue.
   Larger priority number means higher priority.
   Equal priorities are served in insertion order. */
void priorityInsert(struct Queue *q, int value, int priority)
{
    int i;

    if (q->count == q->capacity)
    {
        printf("Priority Queue is full.\n");
        return;
    }

    i = q->count - 1;

    /* Shift lower-priority elements one position to the right */
    while (i >= 0 && q->pq[i].priority < priority)
    {
        q->pq[i + 1] = q->pq[i];
        i--;
    }

    q->pq[i + 1].data = value;
    q->pq[i + 1].priority = priority;
    q->count++;

    printf("Inserted: %d with priority %d\n", value, priority);
}

/* Delete highest-priority element */
void priorityDelete(struct Queue *q)
{
    int i;

    if (q->count == 0)
    {
        printf("Priority Queue is empty.\n");
        return;
    }

    printf("Deleted: %d (priority %d)\n",
           q->pq[0].data, q->pq[0].priority);

    /* Shift remaining elements to the left */
    for (i = 0; i < q->count - 1; i++)
        q->pq[i] = q->pq[i + 1];

    q->count--;
}

/* Display Priority Queue */
void displayPriority(struct Queue *q)
{
    int i;

    if (q->count == 0)
    {
        printf("Priority Queue is empty.\n");
        return;
    }

    printf("Priority Queue (highest priority first):\n");
    for (i = 0; i < q->count; i++)
        printf("Data: %d  Priority: %d\n",
               q->pq[i].data, q->pq[i].priority);
}

void circularMenu(struct Queue *q)
{
    int choice, value;

    do
    {
        printf("\n--- Circular Queue ---");
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Display");
        printf("\n4. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                circularInsert(q, value);
                displayCircular(q);
                break;
            case 2:
                circularDelete(q);
                displayCircular(q);
                break;
            case 3:
                displayCircular(q);
                break;
            case 4:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

void priorityMenu(struct Queue *q)
{
    int choice, value, priority;

    do
    {
        printf("\n--- Priority Queue ---");
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Display");
        printf("\n4. Back");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                printf("Enter priority (larger number = higher priority): ");
                scanf("%d", &priority);
                priorityInsert(q, value, priority);
                displayPriority(q);
                break;
            case 2:
                priorityDelete(q);
                displayPriority(q);
                break;
            case 3:
                displayPriority(q);
                break;
            case 4:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    q->count = 0;
}

int main()
{
    struct Queue q;
    int choice, n;

    do
    {
        printf("\n=== Queue Implementation ===");
        printf("\n1. Circular Queue");
        printf("\n2. Priority Queue");
        printf("\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2)
        {
            printf("Enter queue capacity: ");
            scanf("%d", &n);

            if (n <= 0)
            {
                printf("Capacity must be positive.\n");
                continue;
            }

            if (!createQueue(&q, n))
            {
                printf("Memory allocation failed.\n");
                continue;
            }

            if (choice == 1)
                circularMenu(&q);
            else
                priorityMenu(&q);

            free(q.arr);
            free(q.pq);
        }
        else if (choice != 3)
        {
            printf("Invalid choice.\n");
        }

    } while (choice != 3);

    printf("Program ended.\n");
    return 0;
}
