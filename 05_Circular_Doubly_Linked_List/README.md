# DSA Practical – Program 5: Circular Doubly Linked List with Header

## 1. Practical Question

Implement circular double linked list with header to perform the following operations:
i) Insert by order
ii) Delete by position
iii) Delete by key
iv) Search by position
Display the list contents after each operation.

## 2. Aim

To implement a circular doubly linked list using a header node and perform ordered insertion, deletion by position, deletion by key, and searching by position. The list is displayed after each operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

/* Create the header node. An empty list points back to the header. */
struct Node *createHeader(void) {
    struct Node *head = (struct Node *)malloc(sizeof(struct Node));
    if (head == NULL) {
        printf("Memory allocation failed.\\n");
        exit(1);
    }

    head->next = head;
    head->prev = head;
    return head;
}

/* Insert a new node so that the list remains in ascending order. */
void insertByOrder(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *current;

    if (newNode == NULL) {
        printf("Memory allocation failed.\\n");
        return;
    }

    newNode->data = value;
    current = head->next;

    /* Stop at the first node whose value is greater than value. */
    while (current != head && current->data <= value) {
        current = current->next;
    }

    /* Insert newNode just before current. */
    newNode->next = current;
    newNode->prev = current->prev;
    current->prev->next = newNode;
    current->prev = newNode;

    printf("%d inserted in ascending order.\\n", value);
}

/* Delete the data node at a 1-based position. */
void deleteByPosition(struct Node *head, int position) {
    struct Node *current = head->next;
    int i;

    if (position <= 0 || current == head) {
        printf("Invalid position or list is empty.\\n");
        return;
    }

    for (i = 1; i < position && current != head; i++) {
        current = current->next;
    }

    if (current == head) {
        printf("Position not found.\\n");
        return;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;
    printf("%d deleted from position %d.\\n", current->data, position);
    free(current);
}

/* Delete the first node containing the given key. */
void deleteByKey(struct Node *head, int key) {
    struct Node *current = head->next;

    while (current != head && current->data != key) {
        current = current->next;
    }

    if (current == head) {
        printf("Key %d not found.\\n", key);
        return;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;
    printf("First occurrence of key %d deleted.\\n", key);
    free(current);
}

/* Display the value stored at a 1-based position. */
void searchByPosition(struct Node *head, int position) {
    struct Node *current = head->next;
    int i;

    if (position <= 0) {
        printf("Invalid position.\\n");
        return;
    }

    for (i = 1; i < position && current != head; i++) {
        current = current->next;
    }

    if (current == head) {
        printf("Position not found.\\n");
    } else {
        printf("Element at position %d is %d.\\n", position, current->data);
    }
}

/* Print all data nodes, moving forward from the header. */
void display(struct Node *head) {
    struct Node *current = head->next;

    if (current == head) {
        printf("List is empty.\\n");
        return;
    }

    printf("List: ");
    while (current != head) {
        printf("%d", current->data);
        current = current->next;
        if (current != head) {
            printf(" <-> ");
        }
    }
    printf(" <-> HEAD\\n");
}

/* Release every data node and finally the header node. */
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
        printf("\\n--- Circular Doubly Linked List ---\\n");
        printf("1. Insert by order\\n");
        printf("2. Delete by position\\n");
        printf("3. Delete by key\\n");
        printf("4. Search by position\\n");
        printf("5. Display\\n");
        printf("6. Exit\\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\\n");
                    freeList(head);
                    return 0;
                }
                insertByOrder(head, value);
                display(head);
                break;

            case 2:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\\n");
                    freeList(head);
                    return 0;
                }
                deleteByPosition(head, position);
                display(head);
                break;

            case 3:
                printf("Enter key: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\\n");
                    freeList(head);
                    return 0;
                }
                deleteByKey(head, value);
                display(head);
                break;

            case 4:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\\n");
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
                printf("Memory released. Program ended.\\n");
                return 0;

            default:
                printf("Invalid choice.\\n");
                display(head);
        }
    }

    freeList(head);
    return 0;
}
```

## 4. Sample Input and Output

The following is one sample run. Menu text is repeated by the program after every operation; it is shown here only where needed to make the sequence easy to follow.

```text
Enter your choice: 1
Enter value: 30
30 inserted in ascending order.
List: 30 <-> HEAD

Enter your choice: 1
Enter value: 10
10 inserted in ascending order.
List: 10 <-> 30 <-> HEAD

Enter your choice: 1
Enter value: 20
20 inserted in ascending order.
List: 10 <-> 20 <-> 30 <-> HEAD

Enter your choice: 4
Enter position: 2
Element at position 2 is 20.
List: 10 <-> 20 <-> 30 <-> HEAD

Enter your choice: 2
Enter position: 1
10 deleted from position 1.
List: 20 <-> 30 <-> HEAD

Enter your choice: 3
Enter key: 30
First occurrence of key 30 deleted.
List: 20 <-> HEAD

Enter your choice: 6
Memory released. Program ended.
```

## 5. Program Explanation

The program creates a circular doubly linked list with a special header node. Each data node stores an integer and two links: `prev` points to the previous node and `next` points to the next node.

The last data node's `next` points to the header, and the header's `prev` points to the last data node. Similarly, the first data node's `prev` points to the header. Therefore, the list is circular in both directions.

The menu allows the user to insert values in ascending order, delete a node by its 1-based position, delete the first node matching a key, search for the value at a position, and display the list. After every selected operation, the list is displayed. On exit, all allocated memory is released.

## 6. Header Files

| Header file | Purpose |
| --- | --- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()`, `free()`, and `exit()` for dynamic memory management and error handling. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| --- | --- | --- |
| `head` | `struct Node *` | Points to the special header node. |
| `newNode` | `struct Node *` | Points to the newly allocated node during insertion. |
| `current` | `struct Node *` | Traverses the list to find an insertion, deletion, search, or display position. |
| `temp` | `struct Node *` | Temporarily stores a node while freeing the list. |
| `data` | `int` (structure member) | Stores the integer value in a node. |
| `prev` | `struct Node *` (structure member) | Points to the previous node. |
| `next` | `struct Node *` (structure member) | Points to the next node. |
| `value` | `int` | Stores the value to insert or the key to delete. |
| `position` | `int` | Stores the 1-based position for deletion or searching. |
| `choice` | `int` | Stores the user's menu selection. |
| `i` | `int` | Counts positions while traversing the list. |

## 8. Logic Explanation

### A. Node structure

```c
struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};
```

Each node contains three fields:

| Field | Meaning |
| --- | --- |
| `data` | Integer stored in the node. |
| `prev` | Address of the previous node. |
| `next` | Address of the next node. |

The two pointers make movement possible in both directions.

### B. Creating the header node

```c
struct Node *head = malloc(sizeof(struct Node));
head->next = head;
head->prev = head;
```

`malloc()` reserves memory for one node. The two links initially point to the header itself. This represents an empty circular list and avoids needing a `NULL` link at either end.

### C. Insertion by order

The insertion function first allocates a new node and stores the value in `newNode->data`. It starts traversal at `head->next`.

```c
while (current != head && current->data <= value) {
    current = current->next;
}
```

The loop moves forward while the current node is a data node and its value is less than or equal to the new value. It stops at the first greater value, or at the header if the new value belongs at the end.

The new node is inserted immediately before `current`:

```c
newNode->next = current;
newNode->prev = current->prev;
current->prev->next = newNode;
current->prev = newNode;
```

These four assignments update both forward and backward links. They also work when inserting into an empty list, at the beginning, between nodes, or at the end.

Example: Insert `10`, then `30`, then `20`.

| Operation | List after insertion |
| --- | --- |
| Insert 10 | 10 |
| Insert 30 | 10, 30 |
| Insert 20 | 10, 20, 30 |

The list remains in ascending order.

### D. Delete by position

Positions are counted from 1, and the header node is not counted.

The function starts at the first data node. It rejects a position less than 1 and an empty list. The `for` loop moves to the requested position. If it reaches `head` first, the position does not exist.

For a valid node, these statements bypass it:

```c
current->prev->next = current->next;
current->next->prev = current->prev;
```

Then `free(current)` returns the removed node's memory to the system.

Example: For `10 <-> 20 <-> 30`, deleting position 2 removes `20`, leaving `10 <-> 30`.

### E. Delete by key

The function traverses from the first data node until it finds a node whose `data` equals the key, or reaches the header. If found, it reconnects the previous and next nodes using the same two link updates as deletion by position, then frees the node.

If duplicate values exist, this function deletes only the first matching occurrence.

### F. Search by position

The function moves from the first data node, counting from position 1. If it reaches the header before reaching the requested position, the position is invalid. Otherwise, it prints the node's data. Searching does not modify the list.

### G. Display

The display function begins at `head->next` and follows `next` links until it reaches `head` again. It does not print the header as data; `HEAD` is shown only to make the circular end of the list visible.

### H. Main function and menu

`while (1)` repeatedly shows the menu until the user selects Exit or invalid input is entered. `switch (choice)` calls the function matching the selected operation. After each operation, `display(head)` prints the current list. The Exit case calls `freeList(head)` before terminating.

### I. Memory cleanup

`freeList()` saves the next pointer before freeing the current node. This is important because a freed node must not be accessed. After all data nodes are freed, the header node is freed too.

## 9. Algorithm

1. Start.
2. Create a header node using dynamic memory allocation.
3. Set both `head->next` and `head->prev` to `head`.
4. Display the menu and read the user's choice.
5. If the choice is Insert by order:
   - Create a new node and store the value.
   - Traverse until the first node with a value greater than the new value, or the header.
   - Link the new node before that position.
   - Display the list.
6. If the choice is Delete by position:
   - Traverse to the requested 1-based position.
   - If the position is valid, reconnect its previous and next nodes and free it.
   - Otherwise, print an error message.
   - Display the list.
7. If the choice is Delete by key:
   - Traverse until the first matching key or the header.
   - If found, reconnect its neighboring nodes and free it.
   - Otherwise, print that the key was not found.
   - Display the list.
8. If the choice is Search by position:
   - Traverse to the requested 1-based position.
   - Print the value if the position exists; otherwise print an error.
   - Display the list.
9. If the choice is Display, display the list.
10. If the choice is Exit, free all data nodes and the header, then stop.
11. For any other choice, print an error and display the list.
12. Repeat from Step 4 until the program exits.

## 10. Dry Run

Consider these operations in order:

1. Insert 30
2. Insert 10
3. Insert 20
4. Search position 2
5. Delete position 1
6. Delete key 30

| Step | Operation | Traversal / pointer action | List after operation |
| --- | --- | --- | --- |
| 0 | Create header | `head->next = head`, `head->prev = head` | Empty |
| 1 | Insert 30 | First position is the header; link 30 before header | 30 |
| 2 | Insert 10 | 30 is greater than 10; insert before 30 | 10, 30 |
| 3 | Insert 20 | Skip 10; stop at 30; insert before 30 | 10, 20, 30 |
| 4 | Search position 2 | Move from 10 to 20; print 20 | 10, 20, 30 |
| 5 | Delete position 1 | Unlink and free node 10 | 20, 30 |
| 6 | Delete key 30 | Find 30; unlink and free it | 20 |

At the end of the operations, the only data node remaining contains `20`. The header's `next` and `prev` both point to that node, and that node's `next` and `prev` both point back to the header.

## 11. Important DSA Concepts

- **Doubly linked list:** Each node has both `prev` and `next` pointers, allowing forward and backward movement.
- **Circular linked list:** The last node links to the header, and the first node links backward to the header. There are no `NULL` end links in the normal list.
- **Header node:** A special node used to mark the beginning/end boundary. It does not store a user data element and is not counted as a list position.
- **Ordered insertion:** A new value is placed at the correct position to keep values in ascending order.
- **Dynamic memory allocation:** `malloc()` creates nodes while the program runs; `free()` releases removed nodes.
- **Pointer link updates:** Insertion and deletion change neighboring nodes' `next` and `prev` addresses.

## 12. Time and Space Complexity

Let `n` be the number of data nodes.

| Operation | Best case | Average case | Worst case | Reason |
| --- | --- | --- | --- | --- |
| Insert by order | O(1) | O(n) | O(n) | Best when inserted at the beginning; otherwise traversal may inspect many nodes. |
| Delete by position | O(1) | O(n) | O(n) | The node must be reached by traversing from the first node. |
| Delete by key | O(1) | O(n) | O(n) | The key may be at the first node or may require scanning the whole list. |
| Search by position | O(1) | O(n) | O(n) | The requested position may be first or last/out of range. |
| Display | O(n) | O(n) | O(n) | Every data node is visited. |

**Space complexity:** O(n) for the list because each of the `n` data nodes occupies constant memory. Each individual insertion uses O(1) extra space for its new node. Traversal operations use O(1) extra space.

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

1. **What is a doubly linked list?**  
   A linked list in which every node contains pointers to both the previous and next nodes.

2. **Why is a header node used?**  
   It provides a fixed boundary for the list and makes insertion and deletion at the beginning or end easier to handle.

3. **What makes this list circular?**  
   The first node's `prev` points to the header, and the last node's `next` points to the header.

4. **Why do we update two links when deleting a node?**  
   We connect the previous node to the next node in both directions, so the list remains connected.

5. **What is the worst-case time complexity of searching by position?**  
   O(n), because traversal may visit all data nodes.

## 15. Important Exam Points

| Important statement / function | Purpose | Remember |
| --- | --- | --- |
| `head->next = head; head->prev = head;` | Initializes an empty circular list | Header points to itself in both directions. |
| `malloc(sizeof(struct Node))` | Allocates a node | Check whether the returned pointer is `NULL`. |
| `while (current != head && current->data <= value)` | Finds ordered insertion position | Stops at the first greater value or the header. |
| `newNode->next = current;` and `newNode->prev = current->prev;` | Sets new node's links | Then update both neighboring links. |
| `current->prev->next = current->next;` and `current->next->prev = current->prev;` | Removes a node from the chain | Always `free()` the removed node. |
| `createHeader()` | Creates the header node | Header is not counted as a data element. |
| `insertByOrder()` | Inserts in ascending order | Traversal takes O(n) in the worst case. |
| `deleteByPosition()` | Deletes by 1-based position | Check for invalid position and header. |
| `deleteByKey()` | Deletes first matching value | Duplicate keys: first occurrence is removed. |
| `searchByPosition()` | Finds value at a position | Does not modify the list. |
| `display()` / `freeList()` | Displays / releases nodes | Stop traversal when `current == head`. |
| Circular doubly linked list | Core DSA structure | Every data node has `prev` and `next`; the header closes the circle. |
