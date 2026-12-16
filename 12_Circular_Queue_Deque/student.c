#include <stdio.h>
#include <stdlib.h>

struct Queue
{
    int *a;
    int front, rear, count, capacity;
};

/* Create a queue and allocate its array dynamically */
int createQueue(struct Queue *q, int n)
{
    q->a = (int *)malloc(n * sizeof(int));

    if (q->a == NULL)
        return 0;

    q->capacity = n;
    q->front = 0;
    q->rear = -1;
    q->count = 0;
    return 1;
}

/* Insert at rear: used by Circular Queue and Deque */
int insertRear(struct Queue *q, int value)
{
    if (q->count == q->capacity)
        return 0;

    if (q->count == 0)
        q->front = 0;

    q->rear = (q->rear + 1) % q->capacity;
    q->a[q->rear] = value;
    q->count++;
    return 1;
}

/* Insert at front: used by Deque */
int insertFront(struct Queue *q, int value)
{
    if (q->count == q->capacity)
        return 0;

    if (q->count == 0)
    {
        q->front = q->rear = 0;
    }
    else
    {
        q->front = (q->front - 1 + q->capacity) % q->capacity;
    }

    q->a[q->front] = value;
    q->count++;
    return 1;
}

/* Delete from front: used by Circular Queue and Deque */
int deleteFront(struct Queue *q, int *value)
{
    if (q->count == 0)
        return 0;

    *value = q->a[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->count--;

    if (q->count == 0)
    {
        q->front = 0;
        q->rear = -1;
    }
    return 1;
}

/* Delete from rear: used by Deque */
int deleteRear(struct Queue *q, int *value)
{
    if (q->count == 0)
        return 0;

    *value = q->a[q->rear];
    q->rear = (q->rear - 1 + q->capacity) % q->capacity;
    q->count--;

    if (q->count == 0)
    {
        q->front = 0;
        q->rear = -1;
    }
    return 1;
}

void display(struct Queue *q)
{
    int i, index;

    if (q->count == 0)
    {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue elements: ");
    for (i = 0; i < q->count; i++)
    {
        index = (q->front + i) % q->capacity;
        printf("%d ", q->a[index]);
    }
    printf("\n");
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
        printf("\n4. Back to Main Menu");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                if (insertRear(q, value))
                    printf("Inserted successfully.\n");
                else
                    printf("Circular Queue is full.\n");
                display(q);
                break;

            case 2:
                if (deleteFront(q, &value))
                    printf("Deleted element: %d\n", value);
                else
                    printf("Circular Queue is empty.\n");
                display(q);
                break;

            case 3:
                display(q);
                break;

            case 4:
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);
}

void dequeMenu(struct Queue *q)
{
    int choice, value;

    do
    {
        printf("\n--- Double Ended Queue (Deque) ---");
        printf("\n1. Insert at Front");
        printf("\n2. Insert at Rear");
        printf("\n3. Delete from Front");
        printf("\n4. Delete from Rear");
        printf("\n5. Display");
        printf("\n6. Back to Main Menu");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                if (insertFront(q, value))
                    printf("Inserted at front.\n");
                else
                    printf("Deque is full.\n");
                display(q);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                if (insertRear(q, value))
                    printf("Inserted at rear.\n");
                else
                    printf("Deque is full.\n");
                display(q);
                break;

            case 3:
                if (deleteFront(q, &value))
                    printf("Deleted from front: %d\n", value);
                else
                    printf("Deque is empty.\n");
                display(q);
                break;

            case 4:
                if (deleteRear(q, &value))
                    printf("Deleted from rear: %d\n", value);
                else
                    printf("Deque is empty.\n");
                display(q);
                break;

            case 5:
                display(q);
                break;

            case 6:
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);
}

int main()
{
    struct Queue q;
    int choice, n;

    do
    {
        printf("\n=== Queue Implementation ===");
        printf("\n1. Circular Queue");
        printf("\n2. Double Ended Queue");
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
                dequeMenu(&q);

            free(q.a);
        }
        else if (choice != 3)
        {
            printf("Invalid choice.\n");
        }

    } while (choice != 3);

    printf("Program ended.\n");
    return 0;
}
