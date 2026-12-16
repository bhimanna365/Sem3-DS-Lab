# DSA Practical – Program 7: Circular Doubly Linked List with Header

## 1. Practical Question

Implement circular double linked list with header to perform the following operations:
i) Insert front
ii) Insert rear
iii) Delete by position
iv) Search by key
Display the list contents after each operation.

## 2. Aim

To implement a circular doubly linked list using a header node and perform insertion at the front, insertion at the rear, deletion by position, and searching by key. The list is displayed after every operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

/* Create a header node for the circular doubly linked list. */
struct Node *createHeader(void) {
    struct Node *head = (struct Node *)malloc(sizeof(struct Node));

    if (head == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    head->next = head;
    head->prev = head;
    return head;
}

/* Insert a new node at the front of the list. */
void insertFront(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = head->next;
    newNode->prev = head;
    head->next->prev = newNode;
    head->next = newNode;

    printf("%d inserted at the front.\n", value);
}

/* Insert a new node at the rear of the list. */
void insertRear(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->prev = head->prev;
    newNode->next = head;
    head->prev->next = newNode;
    head->prev = newNode;

    printf("%d inserted at the rear.\n", value);
}

/* Delete the data node at the given 1-based position. */
void deleteByPosition(struct Node *head, int position) {
    struct Node *current = head->next;
    int i;

    if (position <= 0 || current == head) {
        printf("Invalid position or list is empty.\n");
        return;
    }

    for (i = 1; i < position && current != head; i++) {
        current = current->next;
    }

    if (current == head) {
        printf("Position not found.\n");
        return;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;

    printf("%d deleted from position %d.\n", current->data, position);
    free(current);
}

/* Search for the first node containing the given key. */
void searchByKey(struct Node *head, int key) {
    struct Node *current = head->next;
    int position = 1;

    while (current != head && current->data != key) {
        current = current->next;
        position++;
    }

    if (current == head) {
        printf("Key %d not found.\n", key);
    } else {
        printf("Key %d found at position %d.\n", key, position);
    }
}

/* Display the data nodes in forward order. */
void display(struct Node *head) {
    struct Node *current = head->next;

    if (current == head) {
        printf("List is empty.\n");
        return;
    }

    printf("List: HEAD <-> ");
    while (current != head) {
        printf("%d", current->data);
        current = current->next;
        if (current != head) {
            printf(" <-> ");
        }
    }
    printf(" <-> HEAD\n");
}

/* Free all data nodes and then the header node. */
void freeList(struct Node *head) {
    struct Node *current = head->next;

    while (current != head) {
        struct Node *temp = current;
        current = current->next;
        free(temp);
    }

    free(head);
}

int main(void) {
    struct Node *head = createHeader();
    int choice, value, position;

    while (1) {
        printf("\n--- Circular Doubly Linked List with Header ---\n");
        printf("1. Insert front\n");
        printf("2. Insert rear\n");
        printf("3. Delete by position\n");
        printf("4. Search by key\n");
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
                insertFront(head, value);
                display(head);
                break;

            case 2:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                insertRear(head, value);
                display(head);
                break;

            case 3:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                deleteByPosition(head, position);
                display(head);
                break;

            case 4:
                printf("Enter key to search: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                searchByKey(head, value);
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

The following sample demonstrates all four required operations. The menu is repeated by the program after each operation.

```text
Enter your choice: 1
Enter value: 20
20 inserted at the front.
List: HEAD <-> 20 <-> HEAD

Enter your choice: 2
Enter value: 30
30 inserted at the rear.
List: HEAD <-> 20 <-> 30 <-> HEAD

Enter your choice: 1
Enter value: 10
10 inserted at the front.
List: HEAD <-> 10 <-> 20 <-> 30 <-> HEAD

Enter your choice: 4
Enter key to search: 20
Key 20 found at position 2.
List: HEAD <-> 10 <-> 20 <-> 30 <-> HEAD

Enter your choice: 3
Enter position: 2
20 deleted from position 2.
List: HEAD <-> 10 <-> 30 <-> HEAD

Enter your choice: 6
Memory released. Program ended.
```

## 5. Program Explanation

This program implements a circular doubly linked list with a special header node. Each data node stores an integer and two pointers: `prev` points to the previous node and `next` points to the next node.

The header node marks the boundary of the list. In an empty list, both header links point back to the header. In a non-empty list, the first node's `prev` points to the header and the last node's `next` points to the header.

The menu allows the user to insert at the front, insert at the rear, delete a node using its 1-based position, and search for a key. After every operation, the list is displayed. On exit, all allocated memory is released.

## 6. Header Files

| Header file | Purpose |
| --- | --- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()`, `free()`, and `exit()` for dynamic memory allocation, deallocation, and error handling. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| --- | --- | --- |
| `head` | `struct Node *` | Points to the special header node. |
| `newNode` | `struct Node *` | Points to a newly allocated node during insertion. |
| `current` | `struct Node *` | Traverses the list during deletion, searching, and display. |
| `temp` | `struct Node *` | Temporarily stores a node address while freeing memory. |
| `data` | `int` (structure member) | Stores the integer value in a node. |
| `prev` | `struct Node *` (structure member) | Points to the previous node. |
| `next` | `struct Node *` (structure member) | Points to the next node. |
| `choice` | `int` | Stores the menu option selected by the user. |
| `value` | `int` | Stores the value to insert or the key to search. |
| `position` | `int` | Stores the 1-based position for deletion or the found position during searching. |
| `key` | `int` (function parameter) | Value that the search function looks for. |
| `i` | `int` | Counts positions while traversing for deletion. |

## 8. Logic Explanation

### A. Node structure

```c
struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};
```

Each node has three fields:

| Field | Meaning |
| --- | --- |
| `data` | Stores the integer value. |
| `prev` | Stores the address of the previous node. |
| `next` | Stores the address of the next node. |

Because there are two link pointers, traversal can take place in both directions.

### B. Creating the header node

The `createHeader()` function allocates memory for the header using `malloc()`.

```c
head->next = head;
head->prev = head;
```

Both links point to the header itself. This represents an empty circular list. The header is a special node and is not counted as a data element.

### C. Insert at the front

The new node is inserted immediately after the header.

```c
newNode->data = value;
newNode->next = head->next;
newNode->prev = head;
head->next->prev = newNode;
head->next = newNode;
```

The statements work in this order:

1. Store the new value in the node.
2. Make the new node point forward to the old first node.
3. Make the new node point backward to the header.
4. Change the old first node's `prev` pointer to the new node.
5. Change the header's `next` pointer to the new node.

When the list is empty, `head->next` is the header itself. Therefore, the same statements also correctly update the header's `prev` pointer through `head->next->prev`.

Example:

```text
Before: HEAD <-> 20 <-> 30 <-> HEAD
Insert 10 at front:
After:  HEAD <-> 10 <-> 20 <-> 30 <-> HEAD
```

### D. Insert at the rear

The new node is inserted immediately before the header.

```c
newNode->data = value;
newNode->prev = head->prev;
newNode->next = head;
head->prev->next = newNode;
head->prev = newNode;
```

1. Store the value.
2. Set `newNode->prev` to the current last node.
3. Set `newNode->next` to the header.
4. Link the old last node to the new node.
5. Update the header's `prev` pointer to the new last node.

For an empty list, `head->prev` is the header itself, so these statements also correctly create the first data node.

Example:

```text
Before: HEAD <-> 10 <-> 20 <-> HEAD
Insert 30 at rear:
After:  HEAD <-> 10 <-> 20 <-> 30 <-> HEAD
```

### E. Delete by position

Positions are counted from 1, and the header is not counted.

The function starts at the first data node:

```c
struct Node *current = head->next;
```

If the position is zero or negative, or the list is empty, the function prints an error.

The `for` loop moves `current` to the requested position:

```c
for (i = 1; i < position && current != head; i++) {
    current = current->next;
}
```

If `current` becomes `head`, the requested position does not exist.

For a valid node, the two neighboring nodes are connected directly:

```c
current->prev->next = current->next;
current->next->prev = current->prev;
```

Finally, `free(current)` releases the deleted node's memory. These two link updates also work when deleting the first or last data node.

Example:

```text
Before: HEAD <-> 10 <-> 20 <-> 30 <-> HEAD
Delete position 2:
After:  HEAD <-> 10 <-> 30 <-> HEAD
```

### F. Search by key

The function starts from the first data node and checks each node until it finds the key or reaches the header.

```c
while (current != head && current->data != key) {
    current = current->next;
    position++;
}
```

The condition `current != head` is important because the list is circular. It stops traversal when the header is reached again, preventing an infinite loop.

If the header is reached, the key is not present. Otherwise, the function prints the key's 1-based position. If duplicate keys exist, the first occurrence is reported.

### G. Display the list

The display function begins at `head->next` and follows `next` pointers until it reaches the header again.

```c
while (current != head) {
    printf("%d", current->data);
    current = current->next;
}
```

The header is used as the stopping condition and is not printed as a data value. The output shows `HEAD` at both ends to make the circular connection clear.

### H. Main function and menu

The `while (1)` loop repeatedly displays the menu. The `switch (choice)` statement calls the function selected by the user.

After each insertion, deletion, or search, `display(head)` prints the current contents. The Display menu option also calls the display function.

### I. Memory cleanup

`freeList()` visits each data node, saves its next pointer, and then frees the current node. Saving the next pointer first is necessary because a freed node must not be accessed. After all data nodes have been freed, the header node is freed.

## 9. Algorithm

1. Start.
2. Allocate memory for a header node.
3. Set `head->next = head` and `head->prev = head`.
4. Display the menu and read the user's choice.
5. If the choice is Insert front:
   - Allocate a new node and store the value.
   - Set its `next` to the current first node and its `prev` to the header.
   - Update the old first node's `prev`.
   - Update the header's `next`.
   - Display the list.
6. If the choice is Insert rear:
   - Allocate a new node and store the value.
   - Set its `prev` to the current last node and its `next` to the header.
   - Update the old last node's `next`.
   - Update the header's `prev`.
   - Display the list.
7. If the choice is Delete by position:
   - Reject a non-positive position or an empty list.
   - Traverse from the first data node to the required 1-based position.
   - If the header is reached first, report that the position is not found.
   - Otherwise, connect the previous and next nodes and free the selected node.
   - Display the list.
8. If the choice is Search by key:
   - Traverse from the first data node until the key is found or the header is reached.
   - Print the key's position if found; otherwise print a not-found message.
   - Display the list.
9. If the choice is Display, display the list.
10. If the choice is Exit, free all data nodes and the header, then stop.
11. For an invalid choice, print an error and display the list.
12. Repeat from Step 4 until the program exits.

## 10. Dry Run

Consider the following sequence:

1. Insert front: `20`
2. Insert rear: `30`
3. Insert front: `10`
4. Search key: `20`
5. Delete position: `2`

| Step | Operation | Important pointer changes | List after operation |
| --- | --- | --- | --- |
| 0 | Create header | `head->next = head`, `head->prev = head` | Empty |
| 1 | Insert front 20 | Header and new node point to each other in both directions | 20 |
| 2 | Insert rear 30 | Link 20 to 30; link 30 back to header | 20, 30 |
| 3 | Insert front 10 | Link 10 between header and 20 | 10, 20, 30 |
| 4 | Search key 20 | Visit 10, then 20; report position 2 | 10, 20, 30 |
| 5 | Delete position 2 | Connect node 10 directly to node 30; free node 20 | 10, 30 |

**Final circular structure:**

```text
HEAD <-> 10 <-> 30 <-> HEAD
```

The header's `next` points to 10, and its `prev` points to 30. The first node's `prev` and last node's `next` both point back to the header.

## 11. Important DSA Concepts

- **Doubly linked list:** Each node contains pointers to both the previous and next nodes.
- **Circular linked list:** The first and last nodes connect back to the header instead of using `NULL` links.
- **Header node:** A special node that marks the boundary of the list and simplifies insertion and deletion at both ends.
- **Structure:** Combines the data and pointer fields into one node type.
- **Pointers:** Store node addresses and connect nodes.
- **Dynamic memory allocation:** `malloc()` creates nodes while the program runs.
- **Memory deallocation:** `free()` releases deleted nodes and all nodes at program termination.
- **Traversal:** Visits nodes by following their `next` pointers.

## 12. Time and Space Complexity

Let `n` be the number of data nodes.

| Operation | Best case | Average case | Worst case | Explanation |
| --- | --- | --- | --- | --- |
| Insert front | O(1) | O(1) | O(1) | A fixed number of pointer updates are performed. |
| Insert rear | O(1) | O(1) | O(1) | The header's `prev` directly points to the last node. |
| Delete by position | O(1) | O(n) | O(n) | Traversal may be needed to reach the requested position. |
| Search by key | O(1) | O(n) | O(n) | The first node may match, or all nodes may need to be checked. |
| Display | O(n) | O(n) | O(n) | Every data node is visited once. |

**Space complexity:** O(n) for storing `n` data nodes. Each node uses a constant amount of memory. The traversal functions use O(1) extra space.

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

1. **What is a circular doubly linked list?**  
   A linked list in which each node has previous and next pointers, and the list links back to a special header node.

2. **What is the purpose of the header node?**  
   It marks the beginning and end boundary and simplifies insertion and deletion at both ends.

3. **Why does the search loop use `current != head`?**  
   Because the list is circular; reaching the header means one complete traversal has finished.

4. **How is insertion at the rear performed in O(1) time?**  
   The header's `prev` pointer directly gives the last node, so no traversal is required.

5. **What is the worst-case time complexity of searching by key?**  
   O(n), because every data node may need to be checked.

## 15. Important Exam Points

| Important statement / function | Purpose | Remember |
| --- | --- | --- |
| `head->next = head; head->prev = head;` | Initializes an empty circular list | Header points to itself in both directions. |
| `newNode->next = head->next; newNode->prev = head;` | Sets links for front insertion | Update the old first node and header too. |
| `newNode->prev = head->prev; newNode->next = head;` | Sets links for rear insertion | Header's `prev` gives the current last node. |
| `current->prev->next = current->next;` | Updates forward link during deletion | Also update the backward link. |
| `current->next->prev = current->prev;` | Updates backward link during deletion | Then free the removed node. |
| `createHeader()` | Creates the special header node | Empty list links point back to header. |
| `insertFront()` | Inserts at the beginning | O(1). |
| `insertRear()` | Inserts at the end | O(1) using header's `prev`. |
| `deleteByPosition()` | Deletes a node by 1-based position | Stop if traversal reaches header. |
| `searchByKey()` | Finds the first matching key | Stop when key is found or header is reached. |
| `display()` / `freeList()` | Displays / releases nodes | Stop traversal when `current == head`. |
| Circular doubly linked list with header | Core DSA concept | Both forward and backward links form a circle. |
