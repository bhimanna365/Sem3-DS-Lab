# DSA Practical – Program 4: Singly Linked List Operations

## 1. Practical Question

Implement single (circular or Non-circular) linked list to perform the following operations:

i) Insert by order  
ii) Delete by position  
iii) Search for an item by key  
iv) Delete by key  

Display the list contents after each operation.

## 2. Aim

To implement a non-circular singly linked list in C and perform ordered insertion, deletion by position, searching by key, and deletion by key. Display the list after every operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

/* A node stores one integer and the address of the next node. */
struct Node {
    int data;
    struct Node *next;
};

/* Insert a new value so that the list remains in ascending order. */
struct Node *insertByOrder(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *current;

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return head;
    }

    newNode->data = value;
    newNode->next = NULL;

    /* Insert at the beginning when the list is empty or value is smallest. */
    if (head == NULL || value < head->data) {
        newNode->next = head;
        head = newNode;
        return head;
    }

    /* Find the correct position for the new node. */
    current = head;
    while (current->next != NULL && current->next->data <= value) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;

    return head;
}

/* Delete the node at a 1-based position. */
struct Node *deleteByPosition(struct Node *head, int position) {
    struct Node *current;
    struct Node *temp;
    int i;

    if (head == NULL || position <= 0) {
        printf("Invalid position or list is empty.\n");
        return head;
    }

    /* Delete the first node. */
    if (position == 1) {
        temp = head;
        head = head->next;
        printf("Deleted %d from position 1.\n", temp->data);
        free(temp);
        return head;
    }

    current = head;
    for (i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }

    if (current == NULL || current->next == NULL) {
        printf("Position does not exist.\n");
        return head;
    }

    temp = current->next;
    current->next = temp->next;
    printf("Deleted %d from position %d.\n", temp->data, position);
    free(temp);

    return head;
}

/* Search for the first node containing the key. */
void searchByKey(struct Node *head, int key) {
    int position = 1;

    while (head != NULL) {
        if (head->data == key) {
            printf("%d found at position %d.\n", key, position);
            return;
        }
        head = head->next;
        position++;
    }

    printf("%d not found in the list.\n", key);
}

/* Delete the first node containing the key. */
struct Node *deleteByKey(struct Node *head, int key) {
    struct Node *current;
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return head;
    }

    /* The key may be in the first node. */
    if (head->data == key) {
        temp = head;
        head = head->next;
        free(temp);
        printf("%d deleted from the list.\n", key);
        return head;
    }

    current = head;
    while (current->next != NULL && current->next->data != key) {
        current = current->next;
    }

    if (current->next == NULL) {
        printf("%d not found. Nothing deleted.\n", key);
        return head;
    }

    temp = current->next;
    current->next = temp->next;
    free(temp);
    printf("%d deleted from the list.\n", key);

    return head;
}

/* Display all nodes from the first node to NULL. */
void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (head != NULL) {
        printf("%d", head->data);
        if (head->next != NULL) {
            printf(" -> ");
        }
        head = head->next;
    }
    printf(" -> NULL\n");
}

/* Release all dynamically allocated nodes before the program ends. */
void freeList(struct Node *head) {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    struct Node *head = NULL;
    int choice, value, position, key;

    do {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Insert by order\n");
        printf("2. Delete by position\n");
        printf("3. Search by key\n");
        printf("4. Delete by key\n");
        printf("5. Display list\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                head = insertByOrder(head, value);
                display(head);
                break;

            case 2:
                printf("Enter position to delete (starting from 1): ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                head = deleteByPosition(head, position);
                display(head);
                break;

            case 3:
                printf("Enter key to search: ");
                if (scanf("%d", &key) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                searchByKey(head, key);
                display(head);
                break;

            case 4:
                printf("Enter key to delete: ");
                if (scanf("%d", &key) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                head = deleteByKey(head, key);
                display(head);
                break;

            case 5:
                display(head);
                break;

            case 0:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    freeList(head);
    return 0;
}
```

## 4. Sample Input and Output

The following sample inserts three values, searches for a value, deletes by position, deletes by key, and exits. Menu text is shortened here only where repeated.

```text
Enter your choice: 1
Enter value to insert: 30
List: 30 -> NULL

Enter your choice: 1
Enter value to insert: 10
List: 10 -> 30 -> NULL

Enter your choice: 1
Enter value to insert: 20
List: 10 -> 20 -> 30 -> NULL

Enter your choice: 3
Enter key to search: 20
20 found at position 2.
List: 10 -> 20 -> 30 -> NULL

Enter your choice: 2
Enter position to delete (starting from 1): 2
Deleted 20 from position 2.
List: 10 -> 30 -> NULL

Enter your choice: 4
Enter key to delete: 30
30 deleted from the list.
List: 10 -> NULL

Enter your choice: 0
Exiting program.
```

## 5. Program Explanation

This program creates a **non-circular singly linked list**. Each node contains:
- `data`: the integer value.
- `next`: the address of the next node.

The `head` pointer stores the address of the first node. The last node points to `NULL`, which marks the end of the list.

The program uses a menu so the user can select an operation. After insertion, deletion, or searching, it displays the current list. Ordered insertion keeps values in ascending order. If a key occurs more than once, search and delete-by-key work on the first occurrence.

## 6. Header Files

| Header file | Why it is used |
|---|---|
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()` for dynamic memory allocation and `free()` to release memory. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
|---|---|---|
| `data` | `int` | Stores the integer value in a node. |
| `next` | `struct Node *` | Stores the address of the next node. |
| `head` | `struct Node *` | Points to the first node of the list. |
| `newNode` | `struct Node *` | Points to the newly created node during insertion. |
| `current` | `struct Node *` | Traverses the list to find a required node or position. |
| `temp` | `struct Node *` | Temporarily stores the node that is going to be deleted or freed. |
| `value` | `int` | Holds the value to insert. |
| `position` | `int` | Holds the 1-based position to delete or report. |
| `key` | `int` | Holds the value to search for or delete. |
| `choice` | `int` | Stores the menu option selected by the user. |
| `i` | `int` | Controls traversal in deletion by position. |

## 8. Logic Explanation

### A. How the linked list is connected

Suppose the values are `10`, `20`, and `30`.

```text
head
 |
 v
+------+------+\    +------+------+\    +------+------+
|  10  | next | --->|  20  | next | --->|  30  | NULL |
+------+------+     +------+------+     +------+------+
```

Each box is a node. The `next` part stores the address of the following node. The final node stores `NULL`.

### B. Structure declaration

```c
struct Node {
    int data;
    struct Node *next;
};
```

- `struct Node` defines the format of one node.
- `data` stores the element.
- `next` is a pointer to another node of the same structure.
- A pointer is needed because nodes are connected using their memory addresses.

### C. `insertByOrder()`

Purpose: Insert a value in its correct ascending-order position.

1. `malloc(sizeof(struct Node))` requests memory for one new node at runtime.
2. If `malloc()` returns `NULL`, memory was not available, so the function keeps the old list.
3. Store the new value in `newNode->data` and set `newNode->next = NULL`.
4. If the list is empty (`head == NULL`) or the new value is smaller than the first value, insert at the beginning:
   - `newNode->next = head` connects the new node to the old first node.
   - `head = newNode` makes the new node the first node.
5. Otherwise, start from `head` and move while the next node exists and its value is less than or equal to the new value.
6. Link the new node between `current` and the node that was previously after `current`:
   - `newNode->next = current->next`
   - `current->next = newNode`
7. Return `head`, because the first node may have changed.

Example: Insert `20` into `10 -> 30 -> NULL`.

```text
Before: 10 -> 30 -> NULL
                 ^
          insert 20 before 30
After:  10 -> 20 -> 30 -> NULL
```

### D. `deleteByPosition()`

Purpose: Delete the node at a position counted from 1.

1. If the list is empty or the position is 0 or negative, deletion is not possible.
2. If `position == 1`, the first node must be deleted:
   - Save the old first node in `temp`.
   - Move `head` to `head->next`.
   - Use `free(temp)` to release the deleted node's memory.
3. For any later position, start at the first node.
4. The `for` loop moves `current` to the node immediately before the required position.
5. If that node or its next node does not exist, the position is invalid.
6. Otherwise:
   - `temp = current->next` saves the node to delete.
   - `current->next = temp->next` skips over the deleted node.
   - `free(temp)` releases its memory.
7. Return `head`.

Example: Delete position 2 from `10 -> 20 -> 30`.

```text
Before: 10 -> 20 -> 30 -> NULL
              X
After:  10 ------> 30 -> NULL
```

The link from node `10` is changed to point directly to node `30`.

### E. `searchByKey()`

Purpose: Find the first node containing the requested key.

1. Set `position = 1`.
2. The `while (head != NULL)` loop visits nodes one by one.
3. If `head->data == key`, the key is found. Print its position and return.
4. Otherwise, move to the next node using `head = head->next` and increase `position`.
5. If the loop reaches `NULL`, the key is not present.

Example: Search for `30` in `10 -> 20 -> 30`.

| Visit | Value | Match? | Position |
|---|---:|---|---:|
| 1 | 10 | No | 1 |
| 2 | 20 | No | 2 |
| 3 | 30 | Yes | 3 |

### F. `deleteByKey()`

Purpose: Delete the first node whose data equals the key.

1. If `head == NULL`, the list is empty.
2. If the first node contains the key:
   - Save it in `temp`.
   - Move `head` to the next node.
   - Free the old first node.
3. Otherwise, move `current` until the next node contains the key or the end is reached.
4. If `current->next == NULL`, the key was not found.
5. If found, save the matching node in `temp`, connect `current` to the node after `temp`, and free `temp`.
6. Return `head`.

The first-node condition is separate because deleting the first node changes `head`.

### G. `display()`

1. If `head == NULL`, print that the list is empty.
2. Otherwise, print each node's data.
3. Move to the next node until `head` becomes `NULL`.
4. Print `NULL` to show the end of the non-circular list.

### H. `freeList()`

The function visits every remaining node, saves the current node in `temp`, moves `head` forward, and frees the saved node. This prevents memory from remaining allocated after the program ends.

### I. `main()` and menu

- `head = NULL` creates an initially empty list.
- The `do-while` loop repeatedly displays the menu until choice `0` is entered.
- `switch (choice)` selects the requested operation.
- After each operation, `display(head)` shows the updated list. Search does not change the list, but the list is still displayed as required.
- The returned `head` is assigned after insertion and deletion because these operations may change the first node.
- `freeList(head)` releases all remaining nodes before the program exits.

## 9. Algorithm

1. Start.
2. Set `head = NULL`.
3. Display the menu.
4. Read the user's choice.
5. If the choice is **Insert by order**:
   1. Read the value.
   2. Create a new node using dynamic memory allocation.
   3. Find its correct ascending-order position.
   4. Adjust links and update `head` if required.
   5. Display the list.
6. If the choice is **Delete by position**:
   1. Read the 1-based position.
   2. Check whether the position is valid.
   3. Locate and unlink the node.
   4. Free the deleted node.
   5. Display the list.
7. If the choice is **Search by key**:
   1. Read the key.
   2. Traverse the list and compare each node's data with the key.
   3. Print the first matching position or a not-found message.
   4. Display the list.
8. If the choice is **Delete by key**:
   1. Read the key.
   2. Find its first occurrence.
   3. Unlink and free the matching node if it exists.
   4. Display the list.
9. If the choice is **Display**, display the list.
10. If the choice is **Exit**, stop the menu loop.
11. Free all remaining nodes.
12. Stop.

## 10. Dry Run

Assume these operations are performed:

1. Insert `30`.
2. Insert `10`.
3. Insert `20`.
4. Search for `20`.
5. Delete position `2`.
6. Delete key `30`.

| Step | Operation | List after operation | Explanation |
|---:|---|---|---|
| 1 | Insert 30 | `30 -> NULL` | First node becomes 30. |
| 2 | Insert 10 | `10 -> 30 -> NULL` | 10 is smaller, so it becomes the first node. |
| 3 | Insert 20 | `10 -> 20 -> 30 -> NULL` | 20 is linked between 10 and 30. |
| 4 | Search 20 | `10 -> 20 -> 30 -> NULL` | 10 is checked first; 20 is found at position 2. |
| 5 | Delete position 2 | `10 -> 30 -> NULL` | Node 20 is unlinked and freed. |
| 6 | Delete key 30 | `10 -> NULL` | Node 30 is unlinked and freed. |

Final list:

```text
head
 |
 v
+------+------+
|  10  | NULL |
+------+------+
```

## 11. Important DSA Concepts

| Concept | Meaning in this program |
|---|---|
| Singly linked list | A sequence of nodes where each node points to the next node. |
| Node | A structure containing data and a next pointer. |
| Head pointer | Stores the address of the first node. |
| Dynamic memory allocation | `malloc()` creates nodes while the program is running. |
| Pointer traversal | A pointer moves from one node to the next using `next`. |
| Link adjustment | Changing `next` pointers inserts or removes nodes. |
| Deallocation | `free()` releases memory occupied by deleted nodes. |
| Ordered insertion | New values are inserted so that the list stays in ascending order. |

## 12. Time and Space Complexity

Let `n` be the number of nodes in the list.

| Operation | Best case | Average case | Worst case | Reason |
|---|---:|---:|---:|---|
| Insert by order | O(1) | O(n) | O(n) | Best when inserted at the beginning; otherwise traversal may be needed. |
| Delete by position | O(1) | O(n) | O(n) | Deleting position 1 is constant time; later positions require traversal. |
| Search by key | O(1) | O(n) | O(n) | The first node may match; otherwise nodes are checked one by one. |
| Delete by key | O(1) | O(n) | O(n) | The first node may match; otherwise the list is traversed. |
| Display | O(n) | O(n) | O(n) | Every node is visited. |

**Space complexity:** O(n) for storing `n` nodes. Each node uses a constant amount of memory. The operations use O(1) extra pointer variables, not counting the nodes themselves.

## 13. Compilation and Execution

### Linux / macOS

```bash
gcc student.c -o output
./output
```

### Windows (MinGW GCC)

```bash
gcc student.c -o output.exe
output.exe
```

## 14. Important Viva Questions

**1. What is a singly linked list?**  
A linear data structure in which each node stores data and a pointer to the next node.

**2. Why is `head` required?**  
It stores the address of the first node and provides access to the complete list.

**3. Why do we use `malloc()` and `free()`?**  
`malloc()` allocates memory for a node at runtime, and `free()` releases memory when the node is deleted or no longer needed.

**4. How does ordered insertion keep the list sorted?**  
It traverses to the correct position and changes links so the new value is placed between the appropriate nodes.

**5. What is the worst-case time complexity of searching in this linked list?**  
O(n), because the key may be at the last node or may not exist, requiring a check of every node.

## 15. Important Exam Points

| Remember | Key point |
|---|---|
| Node structure | `struct Node { int data; struct Node *next; };` |
| Empty list | `head = NULL` |
| Create node | `malloc(sizeof(struct Node))` |
| Insert at beginning | `newNode->next = head; head = newNode;` |
| Insert in middle/end | `newNode->next = current->next; current->next = newNode;` |
| Delete first node | Save old head, move `head`, then `free()` old node. |
| Delete another node | Connect previous node to the node after the deleted node. |
| Search | Compare `head->data` with `key`, then move using `head = head->next`. |
| End of list | The last node's `next` is `NULL`. |
| Memory cleanup | Free every remaining node before program termination. |
| Complexity | Traversal-based operations take O(n) in the worst case. |
