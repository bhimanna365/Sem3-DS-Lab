# DSA Practical – Program 6: Singly Linked List

## 1. Practical Question

Implement single (circular or Non-circular) linked list to perform the following operations:
i) Insert front
ii) Insert rear
iii) Delete a node with the given key
iv) Search for an item by position
Display the list contents after each operation.

**Implementation choice:** This program uses a non-circular singly linked list.

## 2. Aim

To implement a non-circular singly linked list and perform insertion at the front, insertion at the rear, deletion by key, and searching by position. The list is displayed after every operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Insert a new node at the beginning of the list. */
void insertFront(struct Node **head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = *head;
    *head = newNode;

    printf("%d inserted at the front.\n", value);
}

/* Insert a new node at the end of the list. */
void insertRear(struct Node **head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *current;

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    printf("%d inserted at the rear.\n", value);
}

/* Delete the first node that contains the given key. */
void deleteByKey(struct Node **head, int key) {
    struct Node *current = *head;
    struct Node *previous = NULL;

    while (current != NULL && current->data != key) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Key %d not found.\n", key);
        return;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    printf("Node with key %d deleted.\n", key);
    free(current);
}

/* Search for and display the item at a 1-based position. */
void searchByPosition(struct Node *head, int position) {
    struct Node *current = head;
    int i = 1;

    if (position <= 0) {
        printf("Invalid position.\n");
        return;
    }

    while (current != NULL && i < position) {
        current = current->next;
        i++;
    }

    if (current == NULL) {
        printf("Position not found.\n");
    } else {
        printf("Item at position %d is %d.\n", position, current->data);
    }
}

/* Display all nodes from the head up to NULL. */
void display(struct Node *head) {
    struct Node *current = head;

    if (current == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (current != NULL) {
        printf("%d", current->data);
        current = current->next;
        if (current != NULL) {
            printf(" -> ");
        }
    }
    printf(" -> NULL\n");
}

/* Free all nodes before the program terminates. */
void freeList(struct Node *head) {
    struct Node *current = head;

    while (current != NULL) {
        struct Node *temp = current;
        current = current->next;
        free(temp);
    }
}

int main(void) {
    struct Node *head = NULL;
    int choice, value, position;

    while (1) {
        printf("\n--- Singly Linked List ---\n");
        printf("1. Insert front\n");
        printf("2. Insert rear\n");
        printf("3. Delete a node by key\n");
        printf("4. Search by position\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                insertFront(&head, value);
                display(head);
                break;

            case 2:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                insertRear(&head, value);
                display(head);
                break;

            case 3:
                printf("Enter key to delete: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                deleteByKey(&head, value);
                display(head);
                break;

            case 4:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                searchByPosition(head, position);
                display(head);
                break;

            case 5:
                display(head);
                break;

            case 6:
                freeList(head);
                printf("Memory released. Program ended.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
                display(head);
        }
    }

    freeList(head);
    return 0;
}
```

## 4. Sample Input and Output

This sample demonstrates the four required operations. Menu prompts are shown for the selected operations.

```text
Enter your choice: 1
Enter value: 20
20 inserted at the front.
List: 20 -> NULL

Enter your choice: 2
Enter value: 30
30 inserted at the rear.
List: 20 -> 30 -> NULL

Enter your choice: 1
Enter value: 10
10 inserted at the front.
List: 10 -> 20 -> 30 -> NULL

Enter your choice: 4
Enter position: 2
Item at position 2 is 20.
List: 10 -> 20 -> 30 -> NULL

Enter your choice: 3
Enter key to delete: 20
Node with key 20 deleted.
List: 10 -> 30 -> NULL

Enter your choice: 6
Memory released. Program ended.
```

## 5. Program Explanation

This program implements a **non-circular singly linked list**. Each node stores an integer and a pointer to the next node. The `head` pointer stores the address of the first node. The last node points to `NULL`, which marks the end of the list.

The menu supports four required operations: insert a node at the front, insert a node at the rear, delete the first node containing a given key, and search for the value at a given position. After each operation, the current list is displayed. When the user exits, all allocated nodes are freed.

## 6. Header Files

| Header file | Purpose |
| --- | --- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()`, `free()`, and memory-related functions. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| --- | --- | --- |
| `head` | `struct Node *` | Points to the first node; `NULL` means the list is empty. |
| `newNode` | `struct Node *` | Points to the newly allocated node. |
| `current` | `struct Node *` | Traverses the list to find the end, key, or required position. |
| `previous` | `struct Node *` | Stores the node immediately before the current node during deletion. |
| `temp` | `struct Node *` | Temporarily stores a node address while freeing the list. |
| `data` | `int` (structure member) | Stores the value in a node. |
| `next` | `struct Node *` (structure member) | Stores the address of the next node. |
| `choice` | `int` | Stores the menu option selected by the user. |
| `value` | `int` | Stores the value to insert or the key to delete. |
| `key` | `int` (function parameter) | Value to find and delete. |
| `position` | `int` | 1-based position used for searching. |
| `i` | `int` | Counts nodes while searching by position. |

## 8. Logic Explanation

### A. Creating the node structure

```c
struct Node {
    int data;
    struct Node *next;
};
```

A node has two parts:

| Part | Purpose |
| --- | --- |
| `data` | Holds the integer value. |
| `next` | Holds the address of the next node. |

Unlike an array, linked-list nodes do not need to occupy consecutive memory locations. They are connected using pointers.

### B. The head pointer

```c
struct Node *head = NULL;
```

`head` points to the first node. At the beginning, the list is empty, so `head` is `NULL`.

Example:

```text
head -> 10 -> 20 -> 30 -> NULL
```

### C. Insert at the front

The function receives `struct Node **head`, which is the address of the head pointer. This allows the function to change the original `head` in `main()`.

First, `malloc()` allocates memory for a new node. The program checks whether allocation succeeded.

```c
newNode->data = value;
newNode->next = *head;
*head = newNode;
```

1. Store the new value in the node.
2. Make the new node point to the old first node.
3. Update the head pointer to the new node.

Example: Insert `5` at the front of `10 -> 20`.

| Step | List |
| --- | --- |
| Before insertion | 10 -> 20 -> NULL |
| New node points to old head | 5 -> 10 -> 20 -> NULL |
| Update head | 5 -> 10 -> 20 -> NULL |

This operation takes O(1) time because no traversal is needed.

### D. Insert at the rear

A new node is created and its `next` is set to `NULL`, because it will become the last node.

```c
if (*head == NULL) {
    *head = newNode;
}
```

If the list is empty, the new node itself becomes the first node.

Otherwise, traversal starts from the head:

```c
current = *head;
while (current->next != NULL) {
    current = current->next;
}
current->next = newNode;
```

The loop moves until `current` reaches the last node. The last node is identified by `current->next == NULL`. Its `next` pointer is then connected to the new node.

Example: Insert `40` at the rear.

```text
Before: 10 -> 20 -> NULL
After:  10 -> 20 -> 40 -> NULL
```

### E. Delete a node by key

The function uses two pointers:

- `current` points to the node being checked.
- `previous` points to the node before `current`.

```c
while (current != NULL && current->data != key) {
    previous = current;
    current = current->next;
}
```

The loop continues until the key is found or the end of the list is reached.

There are three important cases:

**Case 1: Key not found**

If `current == NULL`, the key is not present. The function prints a message and returns.

**Case 2: First node contains the key**

If `previous == NULL`, the node to delete is the first node. Update the head:

```c
*head = current->next;
```

**Case 3: Key is in another node**

Connect the previous node directly to the node after the current node:

```c
previous->next = current->next;
```

Finally:

```c
free(current);
```

This releases the memory occupied by the deleted node.

Example: Delete key `20`.

```text
Before: 10 -> 20 -> 30 -> NULL
After:  10 ------> 30 -> NULL
```

If duplicate keys are present, the first matching node is deleted.

### F. Search by position

Positions start from 1. The function initializes:

```c
struct Node *current = head;
int i = 1;
```

It moves forward while the current node exists and the required position has not been reached:

```c
while (current != NULL && i < position) {
    current = current->next;
    i++;
}
```

If `current == NULL`, the requested position does not exist. Otherwise, `current->data` is the required item.

Example:

| Position | Data |
| --- | --- |
| 1 | 10 |
| 2 | 20 |
| 3 | 30 |

Searching position 2 returns `20`.

### G. Display the list

The display function starts at `head` and visits each node:

```c
while (current != NULL) {
    printf("%d", current->data);
    current = current->next;
}
```

It stops when `current` becomes `NULL`. This is the end condition of a non-circular linked list.

### H. Main function and menu

The `while (1)` loop repeatedly displays the menu. The `switch (choice)` statement calls the correct function based on the user's selection.

The calls to `display(head)` after insertion, deletion, and searching ensure that the list contents are displayed after each required operation.

The calls `insertFront(&head, value)` and `insertRear(&head, value)` pass the address of `head`, because these functions may change the first-node pointer.

### I. Freeing memory

Before the program exits, `freeList()` releases every node. It saves the next node's address in `current` before freeing the current node. This prevents the program from trying to read a pointer from already freed memory.

## 9. Algorithm

1. Start.
2. Initialize `head = NULL`.
3. Display the menu and read the user's choice.
4. If the choice is Insert front:
   - Allocate a new node.
   - Store the value in it.
   - Set its `next` pointer to the current head.
   - Update `head` to the new node.
   - Display the list.
5. If the choice is Insert rear:
   - Allocate a new node and set its `next` to `NULL`.
   - If the list is empty, make it the head.
   - Otherwise, traverse to the last node and link it to the new node.
   - Display the list.
6. If the choice is Delete by key:
   - Traverse the list using `current` and `previous`.
   - If the key is found at the first node, update the head.
   - If it is found elsewhere, link the previous node to the next node.
   - Free the deleted node.
   - If the key is absent, display a not-found message.
   - Display the list.
7. If the choice is Search by position:
   - Start from the first node with position counter 1.
   - Move forward until the required position or `NULL` is reached.
   - Print the item if found; otherwise print a not-found message.
   - Display the list.
8. If the choice is Display, display the list.
9. If the choice is Exit, free all nodes and stop.
10. For an invalid choice, print an error and display the list.
11. Repeat from Step 3 until the program exits.

## 10. Dry Run

Consider the following operations:

1. Insert front: `20`
2. Insert rear: `30`
3. Insert front: `10`
4. Search position: `2`
5. Delete key: `20`

| Step | Operation | Important pointer changes | List after operation |
| --- | --- | --- | --- |
| 0 | Initialize | `head = NULL` | Empty |
| 1 | Insert front 20 | New node's `next = NULL`; `head = newNode` | 20 -> NULL |
| 2 | Insert rear 30 | Link node 20's `next` to node 30 | 20 -> 30 -> NULL |
| 3 | Insert front 10 | New node's `next` points to node 20; update head | 10 -> 20 -> 30 -> NULL |
| 4 | Search position 2 | Move from 10 to 20; print 20 | 10 -> 20 -> 30 -> NULL |
| 5 | Delete key 20 | Set node 10's `next` to node 30; free node 20 | 10 -> 30 -> NULL |

**Final list:**

```text
head -> 10 -> 30 -> NULL
```

## 11. Important DSA Concepts

- **Singly linked list:** A collection of nodes where each node stores data and a pointer to the next node.
- **Non-circular linked list:** The last node points to `NULL`.
- **Head pointer:** Stores the address of the first node.
- **Structure:** Combines the data and link fields into one node type.
- **Pointer:** Stores the address of another variable or node.
- **Dynamic memory allocation:** `malloc()` allocates memory for nodes while the program is running.
- **Memory deallocation:** `free()` releases memory when a node is deleted or the program ends.
- **Traversal:** Visiting nodes one by one by following their `next` pointers.

## 12. Time and Space Complexity

Let `n` be the number of nodes in the list.

| Operation | Best case | Average case | Worst case | Explanation |
| --- | --- | --- | --- | --- |
| Insert front | O(1) | O(1) | O(1) | Only a few pointer assignments are needed. |
| Insert rear | O(1) | O(n) | O(n) | Without a tail pointer, traversal may reach the last node. |
| Delete by key | O(1) | O(n) | O(n) | The first node may match, or the whole list may need to be checked. |
| Search by position | O(1) | O(n) | O(n) | The requested node may be at the beginning or near the end / absent. |
| Display | O(n) | O(n) | O(n) | Every node is visited. |

**Space complexity:** O(n) for storing `n` nodes. Each node uses a constant amount of memory. The traversal functions use O(1) extra space.

## 13. Compilation and Execution

Save the source file as `student.c`.

**Linux / macOS:**

```bash
gcc student.c -o output
./output
```

**Windows (MinGW GCC):**

```bash
gcc student.c -o output.exe
output.exe
```

## 14. Important Viva Questions

1. **What is a singly linked list?**  
   A collection of nodes where each node contains data and a pointer to the next node.

2. **What does the head pointer store?**  
   The address of the first node. It is `NULL` when the list is empty.

3. **Why is `struct Node **head` used in insertion and deletion functions?**  
   It allows the function to modify the original head pointer.

4. **What is the condition that identifies the last node in this non-circular list?**  
   The last node has `next == NULL`.

5. **What is the worst-case time complexity of searching for a key or position?**  
   O(n), because the program may have to traverse all nodes.

## 15. Important Exam Points

| Important statement / function | Purpose | Remember |
| --- | --- | --- |
| `struct Node { int data; struct Node *next; };` | Defines a node | Data plus link to next node. |
| `struct Node *head = NULL;` | Initializes an empty list | `NULL` means no first node. |
| `newNode->next = *head; *head = newNode;` | Inserts at front | Update the new node's link before changing head. |
| `while (current->next != NULL)` | Finds the last node | Used for rear insertion. |
| `previous->next = current->next;` | Unlinks a middle or last node | Handle deletion of the first node separately. |
| `free(current);` | Releases deleted node memory | Avoid memory leaks. |
| `insertFront()` | Inserts at beginning | O(1). |
| `insertRear()` | Inserts at end | O(n) without a tail pointer. |
| `deleteByKey()` | Deletes first matching key | Uses `current` and `previous`. |
| `searchByPosition()` | Finds data at a 1-based position | Count nodes starting from 1. |
| `display()` / `freeList()` | Displays / frees all nodes | Stop when pointer becomes `NULL`. |
| Non-circular singly linked list | Core DSA concept | Last node points to `NULL`. |
