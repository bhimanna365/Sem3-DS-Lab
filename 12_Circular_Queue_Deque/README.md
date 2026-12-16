# Program 12 – Circular Queue and Double Ended Queue

## 1. Practical Question

Develop a menu driven program to implement the following types of Queues with array representation by allocating memory dynamically.

i) Circular Queue  
ii) Double ended Queue

**Note:** Define Queue structure and implement the operations.

## 2. Aim

To implement a Circular Queue and a Double Ended Queue (Deque) using dynamically allocated arrays. The program performs insertion, deletion, and display operations through menus.

## 3. Program

```c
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
```

## 4. Sample Input and Output

The following sample demonstrates both queue types. The displayed queue is shown from front to rear.

```text
=== Queue Implementation ===
1. Circular Queue
2. Double Ended Queue
3. Exit
Enter choice: 1
Enter queue capacity: 3

--- Circular Queue ---
1. Insert
2. Delete
3. Display
4. Back to Main Menu
Enter choice: 1
Enter value: 10
Inserted successfully.
Queue elements: 10

--- Circular Queue ---
Enter choice: 1
Enter value: 20
Inserted successfully.
Queue elements: 10 20

--- Circular Queue ---
Enter choice: 2
Deleted element: 10
Queue elements: 20

--- Circular Queue ---
Enter choice: 4

=== Queue Implementation ===
Enter choice: 2
Enter queue capacity: 3

--- Double Ended Queue (Deque) ---
Enter choice: 2
Enter value: 30
Inserted at rear.
Queue elements: 30

--- Double Ended Queue (Deque) ---
Enter choice: 1
Enter value: 20
Inserted at front.
Queue elements: 20 30

--- Double Ended Queue (Deque) ---
Enter choice: 4
Deleted from rear: 30
Queue elements: 20

--- Double Ended Queue (Deque) ---
Enter choice: 6

=== Queue Implementation ===
Enter choice: 3
Program ended.
```

## 5. Program Explanation

The program allows the user to select one of two queue types:

1. **Circular Queue:** Insertion takes place at the rear and deletion takes place at the front. The last array position is connected logically to the first position using modulo (`%`).
2. **Double Ended Queue (Deque):** Insertion and deletion are allowed at both the front and rear.

The `Queue` structure stores a dynamically allocated array, the front and rear indexes, the number of stored elements, and the array capacity. `malloc()` allocates memory when a queue is selected, and `free()` releases it when the user returns to the main menu.

## 6. Header Files

| Header file | Purpose |
| ----------- | ------- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()` for dynamic memory allocation and `free()` for releasing memory. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| -------- | --------- | ------- |
| `q` | `struct Queue` | Holds the queue array and its information. |
| `a` | `int *` | Pointer to the dynamically allocated array. |
| `front` | `int` | Index of the first queue element. |
| `rear` | `int` | Index of the last queue element. |
| `count` | `int` | Number of elements currently stored. |
| `capacity` | `int` | Maximum number of elements. |
| `choice` | `int` | Stores the menu option selected by the user. |
| `n` | `int` | Stores the capacity entered by the user. |
| `value` | `int` | Stores the inserted or deleted element. |
| `i` | `int` | Loop counter used while displaying elements. |
| `index` | `int` | Calculates the actual array position during display. |

## 8. Logic Explanation

### A. Queue structure

```c
struct Queue
{
    int *a;
    int front, rear, count, capacity;
};
```

- `a` is an integer pointer. It points to the array created using `malloc()`.
- `front` identifies the first element.
- `rear` identifies the last element.
- `count` tells how many elements are present.
- `capacity` tells the maximum array size.

Initially:

| Variable | Value | Meaning |
| -------- | ----- | ------- |
| `front` | 0 | Initial front index |
| `rear` | -1 | No rear element yet |
| `count` | 0 | Queue is empty |

### B. Dynamic memory allocation

```c
q->a = (int *)malloc(n * sizeof(int));
```

This allocates memory for `n` integer elements at runtime.

- `n` is the capacity.
- `sizeof(int)` gives the memory size of one integer.
- `malloc()` returns the starting address of the allocated memory.
- `q->a` stores that address.
- If `malloc()` returns `NULL`, allocation failed.

The arrow operator `->` accesses a structure member through a pointer.

After the queue menu finishes, `free(q.a)` releases the allocated memory. This prevents a memory leak.

### C. Circular Queue insertion

The queue is full when:

```c
q->count == q->capacity
```

If it is not full, insertion uses:

```c
q->rear = (q->rear + 1) % q->capacity;
q->a[q->rear] = value;
q->count++;
```

The modulo operator makes the rear index return to zero after reaching the last array position.

Example for capacity 4:

| Old rear | Calculation | New rear |
| -------- | ----------- | -------- |
| 0 | `(0 + 1) % 4` | 1 |
| 1 | `(1 + 1) % 4` | 2 |
| 3 | `(3 + 1) % 4` | 0 |

This reuses empty positions at the beginning of the array.

### D. Circular Queue deletion

The queue is empty when:

```c
q->count == 0
```

Otherwise, the front element is returned and the front index moves forward:

```c
*value = q->a[q->front];
q->front = (q->front + 1) % q->capacity;
q->count--;
```

`value` is a pointer parameter, so `*value` places the deleted item into the variable supplied by the calling function.

If the last item is deleted, the program resets `front` to `0` and `rear` to `-1`.

### E. Double Ended Queue insertion

A Deque permits insertion at both ends.

**Insert at rear:**

```c
q->rear = (q->rear + 1) % q->capacity;
q->a[q->rear] = value;
```

**Insert at front:**

```c
q->front = (q->front - 1 + q->capacity) % q->capacity;
q->a[q->front] = value;
```

Adding `capacity` before `%` prevents a negative index. If the queue is empty, both `front` and `rear` are set to zero for the first inserted item.

### F. Double Ended Queue deletion

**Delete from front:** Return `a[front]`, move `front` one position forward using modulo, and decrease `count`.

**Delete from rear:** Return `a[rear]`, move `rear` one position backward using:

```c
q->rear = (q->rear - 1 + q->capacity) % q->capacity;
```

Both deletion functions first check whether `count` is zero. If the last element is removed, the indexes are reset.

### G. Display operation

```c
for (i = 0; i < q->count; i++)
{
    index = (q->front + i) % q->capacity;
    printf("%d ", q->a[index]);
}
```

The loop displays exactly `count` elements. Modulo ensures that display continues from the beginning of the array when the queue wraps around.

### H. Menu functions

- `circularMenu()` provides insert, delete, display, and back options for Circular Queue.
- `dequeMenu()` provides insertion and deletion at both ends, display, and back options for Deque.
- `main()` selects the queue type, reads capacity, creates the queue, calls the correct menu, and frees the allocated array.

## 9. Algorithm

### A. Create Queue

1. Read the required capacity.
2. Allocate an integer array using `malloc()`.
3. If allocation fails, display an error.
4. Initialize `front = 0`, `rear = -1`, and `count = 0`.

### B. Circular Queue

**Insertion**
1. If `count == capacity`, report queue full.
2. If the queue is empty, set `front = 0`.
3. Update `rear = (rear + 1) % capacity`.
4. Store the new value at `a[rear]`.
5. Increase `count`.

**Deletion**
1. If `count == 0`, report queue empty.
2. Save `a[front]` as the deleted value.
3. Update `front = (front + 1) % capacity`.
4. Decrease `count`.
5. If the queue becomes empty, reset `front = 0` and `rear = -1`.

### C. Double Ended Queue

**Insert at Front**
1. If the queue is full, report overflow.
2. If empty, set `front = rear = 0`.
3. Otherwise update `front = (front - 1 + capacity) % capacity`.
4. Store the value at `a[front]` and increase `count`.

**Insert at Rear**
1. If the queue is full, report overflow.
2. If empty, set `front = 0`.
3. Update `rear = (rear + 1) % capacity`.
4. Store the value at `a[rear]` and increase `count`.

**Delete from Front**
1. If empty, report underflow.
2. Save the front element.
3. Move `front` forward using modulo.
4. Decrease `count`; reset indexes if it becomes zero.

**Delete from Rear**
1. If empty, report underflow.
2. Save the rear element.
3. Move `rear` backward using modulo.
4. Decrease `count`; reset indexes if it becomes zero.

### D. Display

1. If `count == 0`, display that the queue is empty.
2. Otherwise repeat `count` times.
3. Calculate `(front + i) % capacity` and display that array element.

## 10. Dry Run

### A. Circular Queue

Assume capacity = 3.

| Operation | front | rear | count | Queue (front to rear) |
| --------- | ----- | ---- | ----- | --------------------- |
| Initial | 0 | -1 | 0 | Empty |
| Insert 10 | 0 | 0 | 1 | 10 |
| Insert 20 | 0 | 1 | 2 | 10, 20 |
| Delete | 1 | 1 | 1 | 20 |
| Insert 30 | 1 | 2 | 2 | 20, 30 |
| Insert 40 | 1 | 0 | 3 | 20, 30, 40 |

After deleting 10, `front = 1` and `rear = 1`. Inserting 30 moves rear to `(1 + 1) % 3 = 2`; inserting 40 moves it to `(2 + 1) % 3 = 0`, reusing the first array position.

### B. Deque

Assume capacity = 4.

| Operation | front | rear | count | Queue (front to rear) |
| --------- | ----- | ---- | ----- | --------------------- |
| Initial | 0 | -1 | 0 | Empty |
| Insert rear 10 | 0 | 0 | 1 | 10 |
| Insert rear 20 | 0 | 1 | 2 | 10, 20 |
| Insert front 5 | 3 | 1 | 3 | 5, 10, 20 |
| Delete rear | 3 | 0 | 2 | 5, 10 |
| Delete front | 0 | 0 | 1 | 10 |

## 11. Important DSA Concepts

1. **Queue:** A linear data structure that generally follows FIFO (First In, First Out).
2. **Circular Queue:** The last array position is logically connected to the first position.
3. **Deque:** A double ended queue that supports insertion and deletion at both ends.
4. **Array representation:** Elements are stored in consecutive memory locations.
5. **Dynamic memory allocation:** `malloc()` allocates array memory at runtime.
6. **Modulo operator:** `%` wraps an index around the array boundary.
7. **Overflow:** Attempting insertion when the queue is full.
8. **Underflow:** Attempting deletion when the queue is empty.

## 12. Time and Space Complexity

Let `n` be the queue capacity.

| Operation | Time Complexity | Reason |
| --------- | --------------- | ------ |
| Insert at front/rear | `O(1)` | Only indexes and one array position are updated. |
| Delete from front/rear | `O(1)` | Only indexes and one array position are updated. |
| Display | `O(k)` | Displays the `k` elements currently stored. |
| Create queue | `O(n)` space allocation | Allocates `n` integer positions. |

- **Best-case insertion/deletion:** `O(1)`.
- **Average-case insertion/deletion:** `O(1)`.
- **Worst-case insertion/deletion:** `O(1)`.
- **Display:** `O(k)`, where `k` is the number of stored elements.
- **Auxiliary space:** `O(n)` for the dynamically allocated array; the queue metadata uses `O(1)` space.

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

**1. What is a queue?**  
A queue is a linear data structure that follows FIFO (First In, First Out).

**2. What is a Circular Queue?**  
A queue in which the last array position is connected logically to the first position.

**3. What is a Deque?**  
A double ended queue in which insertion and deletion are allowed at both ends.

**4. Why is the modulo operator used in a Circular Queue?**  
It wraps the front or rear index to the beginning when the index reaches the array boundary.

**5. What is the time complexity of insertion and deletion in this implementation?**  
Both are `O(1)` because only indexes and one array position are updated.

## 15. Important Exam Points

| Remember | Key point |
| -------- | --------- |
| Queue structure | Store array pointer, `front`, `rear`, `count`, and `capacity`. |
| Dynamic allocation | `malloc(n * sizeof(int))` |
| Release memory | `free(q.a)` |
| Empty condition | `count == 0` |
| Full condition | `count == capacity` |
| Circular movement | `(index + 1) % capacity` |
| Move backward | `(index - 1 + capacity) % capacity` |
| Circular Queue | Insert at rear; delete at front. |
| Deque | Insert and delete at both front and rear. |
| Display | Visit `count` elements from front using modulo. |
