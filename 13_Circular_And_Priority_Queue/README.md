# Program 13 – Circular Queue and Priority Queue

## 1. Practical Question

Develop a menu driven program to implement the following types of Queues with array representation by allocating memory dynamically.

i) Circular Queue  
ii) Priority Queue

**Note:** Define Queue structure and implement the operations.

## 2. Aim

To implement a Circular Queue and a Priority Queue using dynamically allocated arrays. The program performs insertion, deletion, and display operations through menus.

## 3. Program

```c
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
```

## 4. Sample Input and Output

This sample demonstrates the Circular Queue and Priority Queue. In the Priority Queue, a larger priority number means higher priority.

```text
=== Queue Implementation ===
1. Circular Queue
2. Priority Queue
3. Exit
Enter choice: 1
Enter queue capacity: 3

--- Circular Queue ---
1. Insert
2. Delete
3. Display
4. Back
Enter choice: 1
Enter value: 10
Inserted: 10
Circular Queue: 10

--- Circular Queue ---
Enter choice: 1
Enter value: 20
Inserted: 20
Circular Queue: 10 20

--- Circular Queue ---
Enter choice: 2
Deleted: 10
Circular Queue: 20

--- Circular Queue ---
Enter choice: 4

=== Queue Implementation ===
Enter choice: 2
Enter queue capacity: 3

--- Priority Queue ---
1. Insert
2. Delete
3. Display
4. Back
Enter choice: 1
Enter value: 100
Enter priority (larger number = higher priority): 2
Inserted: 100 with priority 2
Priority Queue (highest priority first):
Data: 100  Priority: 2

--- Priority Queue ---
Enter choice: 1
Enter value: 200
Enter priority (larger number = higher priority): 5
Inserted: 200 with priority 5
Priority Queue (highest priority first):
Data: 200  Priority: 5
Data: 100  Priority: 2

--- Priority Queue ---
Enter choice: 2
Deleted: 200 (priority 5)
Priority Queue (highest priority first):
Data: 100  Priority: 2

--- Priority Queue ---
Enter choice: 4

=== Queue Implementation ===
Enter choice: 3
Program ended.
```

## 5. Program Explanation

The program provides two queue implementations:

1. **Circular Queue:** Elements are inserted at the rear and deleted from the front. The rear and front indexes move circularly using the modulo (`%`) operator.
2. **Priority Queue:** Every element has a data value and a priority. The program stores elements in descending priority order, so the highest-priority element is at index zero and is deleted first.

The `Queue` structure contains dynamically allocated arrays for both implementations. `malloc()` allocates the required memory at runtime, and `free()` releases it after the selected queue menu ends.

**Priority rule used:** A larger priority number represents a higher priority. If two elements have equal priority, they remain in their insertion order.

## 6. Header Files

| Header file | Purpose |
| ----------- | ------- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()` for dynamic memory allocation and `free()` for releasing memory. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| -------- | --------- | ------- |
| `q` | `struct Queue` | Stores arrays and queue information. |
| `arr` | `int *` | Pointer to the dynamically allocated Circular Queue array. |
| `pq` | `struct Element *` | Pointer to the dynamically allocated Priority Queue array. |
| `data` | `int` | Stores the element value in a priority queue entry. |
| `priority` | `int` | Stores the priority of an element. |
| `front` | `int` | Index of the first Circular Queue element. |
| `rear` | `int` | Index of the last Circular Queue element. |
| `count` | `int` | Number of elements currently stored. |
| `capacity` | `int` | Maximum number of elements. |
| `choice` | `int` | Stores the selected menu option. |
| `n` | `int` | Stores the capacity entered by the user. |
| `value` | `int` | Stores an element to be inserted. |
| `i` | `int` | Loop counter and shifting index. |
| `index` | `int` | Calculates the array position during Circular Queue display. |

## 8. Logic Explanation

### A. Structure definitions

```c
struct Element
{
    int data;
    int priority;
};
```

Each Priority Queue entry stores two values: the actual data and its priority.

```c
struct Queue
{
    int *arr;
    struct Element *pq;
    int front, rear, count;
    int capacity;
};
```

- `arr` points to the Circular Queue integer array.
- `pq` points to the Priority Queue array of structures.
- `front` and `rear` are used by the Circular Queue.
- `count` stores the current number of elements.
- `capacity` stores the maximum number of elements.

### B. Dynamic memory allocation

```c
q->arr = (int *)malloc(n * sizeof(int));
q->pq = (struct Element *)malloc(n * sizeof(struct Element));
```

`malloc()` allocates memory at runtime:

- `n * sizeof(int)` reserves space for the Circular Queue.
- `n * sizeof(struct Element)` reserves space for the Priority Queue.

The program checks whether either allocation returned `NULL`. If allocation fails, allocated memory is released and the function reports failure.

After the selected queue menu ends, `free(q.arr)` and `free(q.pq)` release the memory.

### C. Circular Queue insertion

First, check whether the queue is full:

```c
if (q->count == q->capacity)
```

If it is not full, move rear circularly and insert:

```c
q->rear = (q->rear + 1) % q->capacity;
q->arr[q->rear] = value;
q->count++;
```

The modulo operator sends the index back to zero after the last array position.

Example when capacity is 4:

| Old rear | Calculation | New rear |
| -------- | ----------- | -------- |
| 0 | `(0 + 1) % 4` | 1 |
| 1 | `(1 + 1) % 4` | 2 |
| 3 | `(3 + 1) % 4` | 0 |

### D. Circular Queue deletion

Check whether the queue is empty:

```c
if (q->count == 0)
```

If not empty, display the front element, move front forward, and decrease count:

```c
printf("Deleted: %d\n", q->arr[q->front]);
q->front = (q->front + 1) % q->capacity;
q->count--;
```

If the last element is deleted, reset `front = 0` and `rear = -1`.

### E. Circular Queue display

The loop runs exactly `count` times. The actual array position is calculated as:

```c
index = (q->front + i) % q->capacity;
```

This displays elements in FIFO order even when the queue wraps around the end of the array.

### F. Priority Queue insertion

Each new element has a value and priority. The array is maintained in descending priority order.

```c
i = q->count - 1;
while (i >= 0 && q->pq[i].priority < priority)
{
    q->pq[i + 1] = q->pq[i];
    i--;
}
```

The loop shifts elements with lower priority one position to the right. Then the new item is stored:

```c
q->pq[i + 1].data = value;
q->pq[i + 1].priority = priority;
q->count++;
```

Example:

| Inserted item | Priority | Array order (highest first) |
| ------------- | -------- | --------------------------- |
| A | 2 | A(2) |
| B | 5 | B(5), A(2) |
| C | 3 | B(5), C(3), A(2) |

When priorities are equal, the loop does not shift the earlier item. Therefore, equal-priority elements retain FIFO order.

### G. Priority Queue deletion

The highest-priority element is always at index zero:

```c
printf("Deleted: %d", q->pq[0].data);
```

After deleting it, the remaining elements are shifted one position to the left:

```c
for (i = 0; i < q->count - 1; i++)
    q->pq[i] = q->pq[i + 1];

q->count--;
```

This makes the next highest-priority item the first item.

### H. Menu functions

- `circularMenu()` provides insertion, deletion, and display for Circular Queue.
- `priorityMenu()` provides insertion with priority, deletion, and display for Priority Queue.
- `main()` reads the queue type and capacity, allocates memory, calls the selected menu, and frees the memory.

## 9. Algorithm

### A. Circular Queue

**Insertion**
1. If `count == capacity`, display queue full.
2. Update `rear = (rear + 1) % capacity`.
3. Store the value at `arr[rear]`.
4. Increase `count`.

**Deletion**
1. If `count == 0`, display queue empty.
2. Display the element at `arr[front]`.
3. Update `front = (front + 1) % capacity`.
4. Decrease `count`.
5. If count becomes zero, reset `front = 0` and `rear = -1`.

**Display**
1. If empty, display an empty message.
2. Otherwise repeat `count` times.
3. Calculate `(front + i) % capacity` and display the element.

### B. Priority Queue

**Insertion**
1. If `count == capacity`, display queue full.
2. Start from the last occupied index.
3. While existing priority is lower than the new priority, shift that element right.
4. Insert the new data and priority in the empty position.
5. Increase `count`.

**Deletion**
1. If `count == 0`, display queue empty.
2. Delete the element at index zero.
3. Shift all remaining elements one position left.
4. Decrease `count`.

**Display**
1. If empty, display an empty message.
2. Otherwise display every element and its priority from index zero onward.

## 10. Dry Run

### A. Circular Queue

Assume capacity = 3.

| Operation | front | rear | count | Queue |
| --------- | ----- | ---- | ----- | ----- |
| Initial | 0 | -1 | 0 | Empty |
| Insert 10 | 0 | 0 | 1 | 10 |
| Insert 20 | 0 | 1 | 2 | 10, 20 |
| Delete 10 | 1 | 1 | 1 | 20 |
| Insert 30 | 1 | 2 | 2 | 20, 30 |
| Insert 40 | 1 | 0 | 3 | 20, 30, 40 |

The last insertion wraps rear from index 2 to index 0 because `(2 + 1) % 3 = 0`.

### B. Priority Queue

Assume larger priority number means higher priority.

| Operation | Insert / Delete | Priority Queue (highest first) |
| --------- | --------------- | ------------------------------ |
| Initial | — | Empty |
| Insert 100 | 2 | 100(2) |
| Insert 200 | 5 | 200(5), 100(2) |
| Insert 300 | 3 | 200(5), 300(3), 100(2) |
| Delete | Removes 200(5) | 300(3), 100(2) |

The element with priority 5 is deleted first because it has the highest priority.

## 11. Important DSA Concepts

1. **Queue:** A linear data structure that normally follows FIFO (First In, First Out).
2. **Circular Queue:** Uses modulo arithmetic to reuse empty array positions.
3. **Priority Queue:** Each element is served according to its priority.
4. **Array representation:** Stores elements in indexed memory locations.
5. **Structure:** Groups data and priority into one record.
6. **Dynamic memory allocation:** `malloc()` allocates memory at runtime.
7. **Overflow:** Insertion attempted when the queue is full.
8. **Underflow:** Deletion attempted when the queue is empty.
9. **FIFO for equal priorities:** Elements with equal priority are served in insertion order in this program.

## 12. Time and Space Complexity

Let `n` be the queue capacity and `k` be the number of elements currently stored.

| Operation | Circular Queue | Priority Queue |
| --------- | -------------- | -------------- |
| Insertion | `O(1)` | `O(n)` worst case due to shifting |
| Deletion | `O(1)` | `O(n)` due to shifting |
| Display | `O(k)` | `O(k)` |

- **Circular Queue best, average, and worst insertion/deletion:** `O(1)`.
- **Priority Queue insertion:** Best case `O(1)` when no shifting is needed; average and worst case `O(n)`.
- **Priority Queue deletion:** `O(n)` because remaining elements are shifted.
- **Auxiliary storage:** `O(n)` for the dynamically allocated arrays.

## 13. Compilation and Execution

### Linux / macOS

```bash
gcc student.c -o output
./output
```

### Windows (MinGW)

```bash
gcc student.c -o output.exe
output.exe
```

## 14. Important Viva Questions

**1. What is a Circular Queue?**  
A queue in which the last array position is logically connected to the first position.

**2. What is a Priority Queue?**  
A queue in which elements are removed according to priority rather than only arrival order.

**3. Why is modulo used in a Circular Queue?**  
It makes the index return to zero after reaching the last array position.

**4. How is the highest-priority element deleted in this program?**  
Elements are kept in descending priority order, so the highest-priority element is at index zero and is deleted first.

**5. What are the time complexities of insertion and deletion in this Priority Queue implementation?**  
Insertion is `O(n)` in the worst case and deletion is `O(n)` because elements may need to be shifted.

## 15. Important Exam Points

| Remember | Key point |
| -------- | --------- |
| Queue structure | Stores array pointers, `front`, `rear`, `count`, and `capacity`. |
| Priority entry | Store both `data` and `priority` in a structure. |
| Dynamic allocation | Use `malloc()` for arrays and `free()` after use. |
| Circular movement | `(rear + 1) % capacity` |
| Circular deletion | Move `front` using `(front + 1) % capacity`. |
| Priority insertion | Shift lower-priority elements right. |
| Priority deletion | Remove index `0` and shift remaining elements left. |
| Priority rule | Larger number means higher priority in this program. |
| Overflow / underflow | Check full before insertion and empty before deletion. |
