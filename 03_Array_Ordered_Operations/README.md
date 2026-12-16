# Practical 3 – Array Ordered Operations

## 1. Practical Question

Develop a menu-driven program to implement the following operations on an array of integers using dynamic memory allocation:

1. Insert by order
2. Delete by position
3. Search by key
4. Reverse the contents

Display the array contents after each operation.

## 2. Aim

To implement ordered insertion, deletion by position, searching by key, and reversing an integer array using dynamic memory allocation in C.

## 3. Program

The following program is saved in `array_order.c`.

```c
#include <stdio.h>
#include <stdlib.h>

/* Displays all elements of the array. */
void display(int *a, int n)
{
    int i;

    if (n == 0)
    {
        printf("Array is empty.\\n");
        return;
    }

    printf("Array: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\\n");
}

/* Sorts the array in ascending order using bubble sort. */
void sortAscending(int *a, int n)
{
    int i, j, temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

/* Inserts a value at its correct position in ascending order. */
void insertByOrder(int **a, int *n, int *capacity)
{
    int value, i;
    int *temp;

    printf("Enter value to insert: ");
    if (scanf("%d", &value) != 1)
        return;

    /* Reverse may have changed the order, so restore ascending order first. */
    sortAscending(*a, *n);

    if (*n == *capacity)
    {
        *capacity = (*capacity == 0) ? 1 : (*capacity * 2);
        temp = (int *)realloc(*a, (*capacity) * sizeof(int));

        if (temp == NULL)
        {
            printf("Memory allocation failed.\\n");
            return;
        }

        *a = temp;
    }

    i = *n - 1;

    /* Shift larger elements one position to the right. */
    while (i >= 0 && (*a)[i] > value)
    {
        (*a)[i + 1] = (*a)[i];
        i--;
    }

    (*a)[i + 1] = value;
    (*n)++;

    printf("%d inserted in ascending order.\\n", value);
}

/* Deletes an element from a given 1-based position. */
void deleteByPosition(int *a, int *n)
{
    int position, i;

    if (*n == 0)
    {
        printf("Array is empty. Nothing to delete.\\n");
        return;
    }

    printf("Enter position to delete (1 to %d): ", *n);
    if (scanf("%d", &position) != 1)
        return;

    if (position < 1 || position > *n)
    {
        printf("Invalid position.\\n");
        return;
    }

    /* Shift elements after the selected position to the left. */
    for (i = position - 1; i < *n - 1; i++)
        a[i] = a[i + 1];

    (*n)--;
    printf("Element at position %d deleted.\\n", position);
}

/* Searches for the first occurrence of a key. */
void searchByKey(int *a, int n)
{
    int key, i, found = 0;

    printf("Enter key to search: ");
    if (scanf("%d", &key) != 1)
        return;

    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
        {
            printf("%d found at position %d.\\n", key, i + 1);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("%d not found in the array.\\n", key);
}

/* Reverses the array by swapping elements from both ends. */
void reverseArray(int *a, int n)
{
    int left = 0, right = n - 1, temp;

    while (left < right)
    {
        temp = a[left];
        a[left] = a[right];
        a[right] = temp;

        left++;
        right--;
    }

    printf("Array reversed.\\n");
}

int main(void)
{
    int *a, n, capacity, i, choice;

    printf("Enter initial number of elements: ");
    if (scanf("%d", &n) != 1 || n < 0)
    {
        printf("Invalid size.\\n");
        return 1;
    }

    capacity = (n > 0) ? n : 1;
    a = (int *)malloc(capacity * sizeof(int));

    if (a == NULL)
    {
        printf("Memory allocation failed.\\n");
        return 1;
    }

    if (n > 0)
    {
        printf("Enter %d elements: ", n);
        for (i = 0; i < n; i++)
        {
            if (scanf("%d", &a[i]) != 1)
            {
                printf("Invalid input.\\n");
                free(a);
                return 1;
            }
        }
    }

    do
    {
        printf("\\n----- ARRAY OPERATIONS -----\\n");
        printf("1. Insert by order\\n");
        printf("2. Delete by position\\n");
        printf("3. Search by key\\n");
        printf("4. Reverse the contents\\n");
        printf("5. Display array\\n");
        printf("0. Exit\\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
            case 1:
                insertByOrder(&a, &n, &capacity);
                display(a, n);
                break;

            case 2:
                deleteByPosition(a, &n);
                display(a, n);
                break;

            case 3:
                searchByKey(a, n);
                display(a, n);
                break;

            case 4:
                reverseArray(a, n);
                display(a, n);
                break;

            case 5:
                display(a, n);
                break;

            case 0:
                printf("Exiting program.\\n");
                break;

            default:
                printf("Invalid choice. Try again.\\n");
        }
    } while (choice != 0);

    free(a);
    return 0;
}
```

## 4. Sample Input and Output

One sample run:

```text
Enter initial number of elements: 4
Enter 4 elements: 10 20 30 40

----- ARRAY OPERATIONS -----
1. Insert by order
2. Delete by position
3. Search by key
4. Reverse the contents
5. Display array
0. Exit
Enter your choice: 1
Enter value to insert: 25
25 inserted in ascending order.
Array: 10 20 25 30 40

Enter your choice: 2
Enter position to delete (1 to 5): 3
Element at position 3 deleted.
Array: 10 20 30 40

Enter your choice: 3
Enter key to search: 30
30 found at position 3.
Array: 10 20 30 40

Enter your choice: 4
Array reversed.
Array: 40 30 20 10

Enter your choice: 0
Exiting program.
```

## 5. Program Explanation

The program stores integers in a dynamically allocated array.

- `malloc()` allocates memory for the initial elements.
- `realloc()` increases the memory when insertion needs more space.
- `insertByOrder()` places a new value in ascending order.
- `deleteByPosition()` removes the element at the given position.
- `searchByKey()` finds the first matching value.
- `reverseArray()` reverses the array.
- `display()` prints the current array.
- `free()` releases allocated memory before the program ends.

**Important:** Positions shown to the user start from 1, while C array indexes start from 0. Also, reversing changes the order. If ordered insertion is selected afterward, the program first arranges the existing values in ascending order and then inserts the new value.

## 6. Header Files

| Header file | Purpose |
|---|---|
| `stdio.h` | Provides `printf()` and `scanf()`. |
| `stdlib.h` | Provides `malloc()`, `realloc()` and `free()`. |

## 7. Variables Explanation

| Variable | Purpose |
|---|---|
| `a` | Pointer to the dynamically allocated integer array. |
| `n` | Current number of elements. |
| `capacity` | Total allocated array capacity. |
| `choice` | Stores the menu choice. |
| `value` | New value to insert. |
| `position` | Position of the element to delete. |
| `key` | Value to search for. |
| `i`, `j` | Loop counters and array indexes. |
| `temp` | Temporarily stores a value during swapping or a pointer returned by `realloc()`. |
| `left`, `right` | Indexes used to reverse the array. |
| `found` | Indicates whether the search key was found. |

## 8. Logic Explanation

### A. Insert by order

Suppose the array is:

`10 20 30 40`

Insert `25`.

1. Arrange the current array in ascending order.
2. Check whether the allocated capacity is full.
3. If full, increase capacity using `realloc()`.
4. Start comparing from the last element.
5. Shift every element greater than `25` one position right.
6. Place `25` in the empty position.
7. Increase `n` by 1.

Result:

`10 20 25 30 40`

### B. Delete by position

Suppose the array is:

`10 20 30 40`

Delete position `2`.

1. Check whether the position is valid.
2. Convert position to index: `2 - 1 = 1`.
3. Shift the elements after that index one position left.
4. Decrease `n` by 1.

Result:

`10 30 40`

### C. Search by key

Suppose the array is:

`10 20 30 40`

Search for `30`.

1. Start from index `0`.
2. Compare each element with the key.
3. When a match is found, display its position.
4. Stop searching.

Result: `30 found at position 3.`

### D. Reverse the contents

Suppose the array is:

`10 20 30 40`

1. Set `left = 0` and `right = n - 1`.
2. Swap the first and last elements.
3. Move `left` forward and `right` backward.
4. Continue until `left` is no longer less than `right`.

Result:

`40 30 20 10`

## 9. Algorithm

1. Start.
2. Read the initial number of elements.
3. Allocate memory dynamically using `malloc()`.
4. Read the array elements.
5. Display the menu.
6. Read the user's choice.
7. Perform the selected operation:
   - Insert by order: arrange in ascending order, increase capacity if required, shift elements and insert.
   - Delete by position: validate the position and shift elements left.
   - Search by key: compare the key with each element.
   - Reverse: swap elements from both ends.
8. Display the array after the operation.
9. Repeat until the user selects Exit.
10. Release memory using `free()`.
11. Stop.

## 10. Dry Run

Initial array: `10 20 30 40`

**Insert 25**

| Step | Action | Array |
|---|---|---|
| 1 | Start from last element, 40 | 10 20 30 40 |
| 2 | Shift 40 right | 10 20 30 40 _ |
| 3 | Shift 30 right | 10 20 30 30 40 |
| 4 | Place 25 | 10 20 25 30 40 |

**Reverse**

| Step | Action | Array |
|---|---|---|
| 1 | Swap 10 and 40 | 40 20 25 30 10 |
| 2 | Swap 20 and 30 | 40 30 25 20 10 |
| 3 | Middle element remains | 40 30 25 20 10 |

## 11. Important DSA Concepts

- **Array:** Stores elements of the same data type in contiguous memory locations.
- **Dynamic memory allocation:** Memory is allocated during program execution.
- **Ordered insertion:** Inserts an element at the correct position to maintain ascending order.
- **Deletion:** Removes an element by shifting later elements to the left.
- **Linear search:** Checks elements one by one to find a key.
- **Reversal:** Changes the order of elements by swapping from both ends.
- **Pointer:** Stores the address of another variable or memory block.
- **`realloc()`:** Changes the size of an allocated memory block.

## 12. Time and Space Complexity

Let `n` be the number of elements.

| Operation | Time Complexity | Reason |
|---|---|---|
| Insert by order | O(n) | Sorting and shifting may take linear or quadratic time; bubble sort makes the worst case O(n²). |
| Delete by position | O(n) | Elements may need to be shifted. |
| Search by key | O(n) | Linear search checks elements one by one. |
| Reverse | O(n) | Each element is involved in at most one swap. |
| Display | O(n) | Every element is printed. |

**Auxiliary space:** O(1) for the operations, excluding the dynamically allocated array. The array itself uses O(n) space.

## 13. Compilation and Execution

Using GCC:

```bash
gcc array_order.c -o array_order
./array_order
```

On Windows:

```bash
gcc array_order.c -o array_order.exe
array_order.exe
```

## 14. Important Viva Questions

**1. What is dynamic memory allocation?**  
Allocating memory during program execution as required.

**2. What is the use of `malloc()`?**  
It allocates a block of memory dynamically.

**3. What is the use of `realloc()`?**  
It changes the size of previously allocated memory.

**4. What is ordered insertion?**  
Inserting a new element at its correct position to maintain a sorted array.

**5. What is the time complexity of linear search?**  
O(n), because elements may be checked one by one.

## 15. Important Exam Points

- Use `malloc()` for initial dynamic memory allocation.
- Use `realloc()` when more capacity is needed.
- Use `free()` to release allocated memory.
- In ordered insertion, shift larger elements to the right.
- In deletion, shift later elements to the left.
- Linear search compares the key with each array element.
- Reverse the array by swapping elements from both ends.
- User positions are 1-based; array indexes are 0-based.
