# DSA Practical – Program 2: Array Operations

## 1. Practical Question

**2. Develop a menu driven program to implement the following operations on an array of integers with dynamic memory allocation.**

i) Insert by position  
ii) Delete by key  
iii) Search by position  
iv) Reverse the contents.  

**Display the array contents after each operation.**

## 2. Aim

To implement insertion, deletion, searching by position, and reversal on an integer array using dynamic memory allocation in C. The program displays the array after every selected operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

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

void insert(int **a, int *n, int *capacity)
{
    int pos, value, i;
    int *temp;

    printf("Enter position to insert (1 to %d): ", *n + 1);
    scanf("%d", &pos);

    if (pos < 1 || pos > *n + 1)
    {
        printf("Invalid position!\\n");
        return;
    }

    if (*n == *capacity)
    {
        int new_capacity = (*capacity == 0) ? 1 : *capacity * 2;
        temp = realloc(*a, new_capacity * sizeof(int));

        if (temp == NULL)
        {
            printf("Memory allocation failed!\\n");
            return;
        }

        /* realloc may move the array, so update the caller's pointer. */
        *a = temp;
        *capacity = new_capacity;
    }

    printf("Enter value to insert: ");
    scanf("%d", &value);

    for (i = *n; i >= pos; i--)
        (*a)[i] = (*a)[i - 1];

    (*a)[pos - 1] = value;
    (*n)++;
}

void deleteByKey(int *a, int *n)
{
    int key, i, found = 0;

    printf("Enter key to delete: ");
    scanf("%d", &key);

    for (i = 0; i < *n; i++)
    {
        if (a[i] == key)
        {
            found = 1;
            break;
        }
    }

    if (found)
    {
        for (; i < *n - 1; i++)
            a[i] = a[i + 1];

        (*n)--;
        printf("%d deleted successfully.\\n", key);
    }
    else
        printf("Key not found!\\n");
}

void searchByPosition(int *a, int n)
{
    int pos;

    printf("Enter position to search (1 to %d): ", n);
    scanf("%d", &pos);

    if (pos >= 1 && pos <= n)
        printf("Element at position %d is %d.\\n", pos, a[pos - 1]);
    else
        printf("Invalid position!\\n");
}

void reverse(int *a, int n)
{
    int i, temp;

    for (i = 0; i < n / 2; i++)
    {
        temp = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = temp;
    }
}

int main(void)
{
    int *a, n, capacity, i, choice;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n < 0)
    {
        printf("Invalid array size!\\n");
        return 1;
    }

    capacity = (n == 0) ? 1 : n;
    a = malloc(capacity * sizeof(int));

    if (a == NULL)
    {
        printf("Memory allocation failed!\\n");
        return 1;
    }

    printf("Enter %d array elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    display(a, n);

    do
    {
        printf("\\n----- ARRAY MENU -----");
        printf("\\n1. Insert by Position");
        printf("\\n2. Delete by Key");
        printf("\\n3. Search by Position");
        printf("\\n4. Reverse the Array");
        printf("\\n5. Exit");
        printf("\\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\\n");
            free(a);
            return 1;
        }

        switch (choice)
        {
            case 1:
                insert(&a, &n, &capacity);
                break;

            case 2:
                deleteByKey(a, &n);
                break;

            case 3:
                searchByPosition(a, n);
                break;

            case 4:
                reverse(a, n);
                printf("Array reversed successfully.\\n");
                break;

            case 5:
                printf("Exiting program...\\n");
                break;

            default:
                printf("Invalid choice!\\n");
        }

        if (choice >= 1 && choice <= 4)
            display(a, n);

    } while (choice != 5);

    free(a);
    return 0;
}
```

## 4. Sample Input and Output

```text
Enter number of elements: 5
Enter 5 array elements: 10 20 30 40 50
Array: 10 20 30 40 50

----- ARRAY MENU -----
1. Insert by Position
2. Delete by Key
3. Search by Position
4. Reverse the Array
5. Exit
Enter your choice: 1
Enter position to insert (1 to 6): 3
Enter value to insert: 25
Array: 10 20 25 30 40 50

----- ARRAY MENU -----
1. Insert by Position
2. Delete by Key
3. Search by Position
4. Reverse the Array
5. Exit
Enter your choice: 2
Enter key to delete: 40
40 deleted successfully.
Array: 10 20 25 30 50

----- ARRAY MENU -----
1. Insert by Position
2. Delete by Key
3. Search by Position
4. Reverse the Array
5. Exit
Enter your choice: 3
Enter position to search (1 to 5): 4
Element at position 4 is 30.
Array: 10 20 25 30 50

----- ARRAY MENU -----
1. Insert by Position
2. Delete by Key
3. Search by Position
4. Reverse the Array
5. Exit
Enter your choice: 4
Array reversed successfully.
Array: 50 30 25 20 10

----- ARRAY MENU -----
1. Insert by Position
2. Delete by Key
3. Search by Position
4. Reverse the Array
5. Exit
Enter your choice: 5
Exiting program...
```

## 5. Program Explanation

The program stores integers in a dynamically allocated array. It provides a menu to insert an element at a given position, delete the first occurrence of a key, display the element at a given position, and reverse the array. After every operation (choices 1–4), it displays the updated array.

**Position convention:** Positions entered by the user start from 1, while C array indexes start from 0. Therefore, position `pos` is accessed using index `pos - 1`.

## 6. Header Files

| Header file | Purpose |
|---|---|
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()`, `realloc()`, and `free()` for dynamic memory management. |

## 7. Variables Explanation

| Variable | Data type | Purpose |
|---|---|---|
| `a` | `int *` | Points to the dynamically allocated integer array. |
| `n` | `int` | Current number of elements in the array. |
| `capacity` | `int` | Number of integer positions currently allocated. |
| `choice` | `int` | Stores the menu choice. |
| `i` | `int` | Loop counter and array index. |
| `pos` | `int` | Position for insertion or searching. |
| `value` | `int` | New value to insert. |
| `key` | `int` | Value to be deleted. |
| `found` | `int` | Indicates whether the key was found. |
| `temp` | `int` / `int *` | Temporarily stores a value during swapping or a pointer returned by `realloc()`. |
| `new_capacity` | `int` | New allocated capacity when the array becomes full. |

## 8. Logic Explanation

### Step 1: Allocate memory dynamically

```c
capacity = (n == 0) ? 1 : n;
a = malloc(capacity * sizeof(int));
```

- `n` is the number of elements entered by the user.
- `sizeof(int)` gives the memory size of one integer.
- `malloc()` allocates memory while the program is running.
- `capacity` records how many elements can fit in the allocated memory.

The program checks `a == NULL` to detect allocation failure.

### Step 2: Display the array

```c
for (i = 0; i < n; i++)
    printf("%d ", a[i]);
```

The loop visits each element from index 0 to `n - 1` and prints it. If `n` is zero, the function displays that the array is empty.

### Step 3: Insert by position

Suppose the array is:

```text
10 20 30 40
```

Insert `25` at position 3.

First, check that the position is between 1 and `n + 1`.

If the allocated array is full, `realloc()` increases its capacity. The pointer is passed by address (`int **a`) so that the updated memory address can be returned to `main()`.

```c
for (i = *n; i >= pos; i--)
    (*a)[i] = (*a)[i - 1];
```

This loop shifts elements one position to the right to make space.

```c
(*a)[pos - 1] = value;
(*n)++;
```

The new value is placed at the required index, and the element count increases.

Result:

```text
Before: 10 20 30 40
After:  10 20 25 30 40
```

### Step 4: Delete by key

Suppose the array is:

```text
10 20 25 30 40
```

Delete key `30`.

First, search for the key:

```c
if (a[i] == key)
```

When the key is found, shift all following elements one position to the left:

```c
for (; i < *n - 1; i++)
    a[i] = a[i + 1];
```

Finally:

```c
(*n)--;
```

Decreases the number of elements by one.

Result:

```text
Before: 10 20 25 30 40
After:  10 20 25 40
```

If duplicate keys exist, this program deletes only the first occurrence.

### Step 5: Search by position

```c
if (pos >= 1 && pos <= n)
    printf("%d", a[pos - 1]);
```

The program checks whether the position is valid. It then displays the element at index `pos - 1`.

Example:

```text
Array: 10 20 25 40
Position: 3
Element: 25
```

This operation searches by position, not by value.

### Step 6: Reverse the array

```c
for (i = 0; i < n / 2; i++)
{
    temp = a[i];
    a[i] = a[n - 1 - i];
    a[n - 1 - i] = temp;
}
```

The first element is swapped with the last, the second with the second-last, and so on. Only half the array needs to be traversed.

Example:

```text
Before: 10 20 30 40 50
After:  50 40 30 20 10
```

### Step 7: Menu and display after each operation

The `do-while` loop repeatedly displays the menu. The `switch` statement calls the selected operation. After choices 1, 2, 3, or 4, `display()` prints the array.

### Step 8: Release memory

```c
free(a);
```

Releases the dynamically allocated memory when the user exits.

## 9. Algorithm

1. Start.
2. Read the initial number of elements `n`.
3. Set the capacity and allocate memory using `malloc()`.
4. Read the array elements.
5. Display the array.
6. Display the menu and read the user's choice.
7. If choice is 1:
   - Read the insertion position and value.
   - Check whether the position is valid.
   - Increase capacity using `realloc()` if the array is full.
   - Shift elements right.
   - Insert the value and increase `n`.
8. If choice is 2:
   - Read the key.
   - Search for its first occurrence.
   - If found, shift following elements left and decrease `n`.
   - Otherwise, display key not found.
9. If choice is 3:
   - Read the position.
   - If valid, display the element at that position.
   - Otherwise, display invalid position.
10. If choice is 4:
    - Swap the first and last elements, then the second and second-last, until the middle is reached.
11. If choice is 5, exit the menu.
12. After each operation from 1 to 4, display the array.
13. Repeat until the user selects 5.
14. Release memory using `free()`.
15. Stop.

## 10. Dry Run

Initial array:

```text
10 20 30 40 50
```

| Operation | Action | Array after operation |
|---|---|---|
| Initial | Read 5 elements | 10 20 30 40 50 |
| Insert | Insert 25 at position 3 | 10 20 25 30 40 50 |
| Delete | Delete key 40 | 10 20 25 30 50 |
| Search | Search position 4 | Element = 30; array unchanged |
| Reverse | Reverse all elements | 50 30 25 20 10 |

**Insertion trace:**

| Step | Array |
|---|---|
| Initial | 10 20 30 40 50 |
| Shift 50 right | 10 20 30 40 50 50 |
| Shift 40 right | 10 20 30 40 40 50 |
| Shift 30 right | 10 20 30 30 40 50 |
| Insert 25 | 10 20 25 30 40 50 |

**Reversal trace:**

| Swap | Array |
|---|---|
| Swap 10 and 50 | 50 20 25 30 10 |
| Swap 20 and 30 | 50 30 25 20 10 |

Final array: `50 30 25 20 10`.

## 11. Important DSA Concepts

### 1. Array
An array stores multiple elements of the same data type in continuous memory locations.

### 2. Dynamic Memory Allocation
Memory is allocated during program execution using `malloc()` and can be resized using `realloc()`.

### 3. Pointer
A pointer stores a memory address. Here, `a` points to the first element of the integer array.

### 4. Insertion
Insertion adds a new element at a specified position. Elements are shifted right to make space.

### 5. Deletion
Deletion removes an element. Following elements are shifted left to fill the empty position.

### 6. Searching by Position
Accesses an element using its position. Position 1 corresponds to index 0.

### 7. Reversal
Reversal changes the order of elements by swapping elements from opposite ends.

## 12. Time and Space Complexity

Let `n` be the current number of elements.

| Operation | Best case | Average case | Worst case |
|---|---|---|---|
| Insert by position | O(1) | O(n) | O(n) |
| Delete by key | O(n) | O(n) | O(n) |
| Search by position | O(1) | O(1) | O(1) |
| Reverse | O(n) | O(n) | O(n) |
| Display | O(n) | O(n) | O(n) |

**Explanation:**

- **Insertion:** Inserting at the end requires no shifting, while inserting near the beginning shifts many elements. Resizing with `realloc()` can also require copying elements.
- **Deletion:** The program may scan the array to find the key and shift elements after it.
- **Search by position:** Direct array indexing takes constant time.
- **Reverse:** Approximately half the elements are swapped, so the work is proportional to `n`.
- **Display:** Every element is printed once.

**Space complexity:** O(n), because the array stores `n` integers. The reversal operation uses O(1) extra space.

## 13. Compilation and Execution

Save the program as `array.c`.

**Compile:**

```bash
gcc array.c -o array
```

**Run on Linux/macOS:**

```bash
./array
```

**Run on Windows:**

```bash
array.exe
```

## 14. Important Viva Questions

**Q1. What is dynamic memory allocation?**  
A: It is the process of allocating memory during program execution using functions such as `malloc()` and `realloc()`.

**Q2. How is insertion performed at a given position?**  
A: Shift the elements from that position one place to the right and insert the new value.

**Q3. What is the difference between deletion by key and searching by position?**  
A: Deletion by key finds a value and removes it. Searching by position accesses the value at a specified index position.

**Q4. How does the reverse operation work?**  
A: It swaps the first element with the last, the second with the second-last, and continues until the middle.

**Q5. What is the time complexity of reversing an array?**  
A: O(n), because the algorithm performs approximately `n/2` swaps.

## 15. Important Exam Points

| Concept | Important statement |
|---|---|
| Dynamic allocation | `malloc(capacity * sizeof(int))` |
| Resize memory | `realloc(*a, new_capacity * sizeof(int))` |
| Insert | Shift elements right |
| Delete | Shift elements left |
| Search by position | `a[pos - 1]` |
| Reverse | Swap `a[i]` and `a[n - 1 - i]` |
| Display | Traverse from index 0 to `n - 1` |
| Release memory | `free(a)` |

**Remember these four operation logics:**

1. Insert → Shift right.
2. Delete → Shift left.
3. Search by position → Use `pos - 1`.
4. Reverse → Swap first and last, moving inward.
