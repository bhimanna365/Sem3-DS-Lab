# DSA Practical – Program 9: Circular Doubly Linked List with Header

## 1. Practical Question

Implement circular double linked list with header to perform the following operations:

i) Insert by order  
ii) Delete rear  
iii) Delete Front  
iv) Search for an item by position  

Display the list contents after each operation.

## 2. Aim

To implement a circular doubly linked list with a header node in C. The program inserts values in ascending order, deletes nodes from the front and rear, searches by position, and displays the list after every operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head;   // Header node

void initialize()
{
    head = (struct Node *)malloc(sizeof(struct Node));
    head->next = head;
    head->prev = head;
}

void display()
{
    struct Node *temp = head->next;

    if (temp == head)
    {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (temp != head)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("HEAD\n");
}

void insertByOrder(int value)
{
    struct Node *newNode, *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;

    temp = head->next;
    while (temp != head && temp->data <= value)
        temp = temp->next;

    newNode->next = temp;
    newNode->prev = temp->prev;
    temp->prev->next = newNode;
    temp->prev = newNode;

    printf("%d inserted in sorted order.\n", value);
}

void deleteFront()
{
    struct Node *temp;

    if (head->next == head)
    {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    temp = head->next;
    head->next = temp->next;
    temp->next->prev = head;

    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void deleteRear()
{
    struct Node *temp;

    if (head->prev == head)
    {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    temp = head->prev;
    temp->prev->next = head;
    head->prev = temp->prev;

    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void searchByPosition(int pos)
{
    struct Node *temp = head->next;
    int i = 1;

    if (pos < 1)
    {
        printf("Invalid position.\n");
        return;
    }

    while (temp != head && i < pos)
    {
        temp = temp->next;
        i++;
    }

    if (temp == head)
        printf("Invalid position. Node not found.\n");
    else
        printf("Element at position %d: %d\n", pos, temp->data);
}

int main()
{
    int choice, value, pos;

    initialize();

    do
    {
        printf("\n--- Circular Doubly Linked List ---\n");
        printf("1. Insert by order\n");
        printf("2. Delete rear\n");
        printf("3. Delete front\n");
        printf("4. Search by position\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertByOrder(value);
                display();
                break;

            case 2:
                deleteRear();
                display();
                break;

            case 3:
                deleteFront();
                display();
                break;

            case 4:
                printf("Enter position (starting from 1): ");
                scanf("%d", &pos);
                searchByPosition(pos);
                display();
                break;

            case 5:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 5);

    while (head->next != head)
    {
        struct Node *temp = head->next;
        head->next = temp->next;
        temp->next->prev = head;
        free(temp);
    }
    free(head);

    return 0;
}
```

## 4. Sample Input and Output

The following sample inserts `30`, `10`, and `20` in that order. The list is maintained in ascending order.

```text
--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 1
Enter value: 30
30 inserted in sorted order.
List: 30 <-> HEAD

--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 1
Enter value: 10
10 inserted in sorted order.
List: 10 <-> 30 <-> HEAD

--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 1
Enter value: 20
20 inserted in sorted order.
List: 10 <-> 20 <-> 30 <-> HEAD

--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 4
Enter position (starting from 1): 2
Element at position 2: 20
List: 10 <-> 20 <-> 30 <-> HEAD

--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 3
Deleted element: 10
List: 20 <-> 30 <-> HEAD

--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 2
Deleted element: 30
List: 20 <-> HEAD

--- Circular Doubly Linked List ---
1. Insert by order
2. Delete rear
3. Delete front
4. Search by position
5. Exit
Enter your choice: 5
Exiting program.
```

## 5. Program Explanation

This program uses a **circular doubly linked list with a header node**.

Each data node stores:
- An integer value (`data`).
- The address of the previous node (`prev`).
- The address of the next node (`next`).

The header node does not store a list value. It acts as a fixed starting point. In an empty list, both `head->next` and `head->prev` point back to the header. In a non-empty list, the last node points forward to the header and the first node points backward to the header.

The menu provides four operations:
1. Insert a value in ascending order.
2. Delete the last node.
3. Delete the first node.
4. Display the value at a given 1-based position.

After each operation, the list is displayed. Selecting Exit frees all remaining nodes and the header node.

## 6. Header Files

| Header file | Purpose |
| --- | --- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()` for dynamic memory allocation and `free()` for releasing memory. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| --- | --- | --- |
| `head` | `struct Node *` | Points to the header node of the circular list. |
| `data` | `int` | Stores the value in a data node. |
| `prev` | `struct Node *` | Points to the previous node. |
| `next` | `struct Node *` | Points to the next node. |
| `newNode` | `struct Node *` | Points to a newly allocated node during insertion. |
| `temp` | `struct Node *` | Traverses the list or holds a node to be deleted. |
| `value` | `int` | Value entered for insertion. |
| `pos` | `int` | 1-based position used in searching. |
| `i` | `int` | Counts positions during search. |
| `choice` | `int` | Stores the menu choice. |

## 8. Logic Explanation

### A. Node structure

```c
struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};
```

A doubly linked list node has three fields:

| Field | Meaning |
| --- | --- |
| `data` | Stores the integer |
| `prev` | Address of the previous node |
| `next` | Address of the next node |

Unlike a singly linked list, a doubly linked list can move in both directions.

### B. Header node and circular links

```c
struct Node *head;

void initialize()
{
    head = (struct Node *)malloc(sizeof(struct Node));
    head->next = head;
    head->prev = head;
}
```

- `malloc()` creates memory for the header node.
- `head` points to this header.
- `head->next = head` means the next link of the header points to itself.
- `head->prev = head` means the previous link also points to itself.

Therefore, an empty list is represented as:

```text
       +----------------+
       |     HEADER     |
       +----------------+
          ^          |
          |__________|
```

For a non-empty list, the first node's `prev` points to the header and the last node's `next` points to the header.

### C. Insert by order

The function `insertByOrder(value)` inserts values in ascending order.

First, memory is allocated:

```c
newNode = (struct Node *)malloc(sizeof(struct Node));
```

If allocation fails, the function prints an error and returns. Otherwise, the value is stored:

```c
newNode->data = value;
```

The correct insertion location is found using:

```c
temp = head->next;
while (temp != head && temp->data <= value)
    temp = temp->next;
```

- Start from the first data node.
- Continue while the header has not been reached and the current value is less than or equal to the new value.
- Stop at the first node whose value is greater than the new value, or at the header.

The new node is inserted just before `temp` using four link changes:

```c
newNode->next = temp;
newNode->prev = temp->prev;
temp->prev->next = newNode;
temp->prev = newNode;
```

These statements connect the new node to both neighboring nodes.

**Example:** Insert `20` into `10 <-> 30`.

| Link update | Result |
| --- | --- |
| `newNode->next = temp` | New node points forward to 30. |
| `newNode->prev = temp->prev` | New node points backward to 10. |
| `temp->prev->next = newNode` | 10 points forward to 20. |
| `temp->prev = newNode` | 30 points backward to 20. |

Result: `10 <-> 20 <-> 30`.

The same four link updates also work when inserting at the beginning, at the end, or into an empty list because the header node is used as the boundary.

### D. Delete front

```c
if (head->next == head)
```

This condition checks whether the list is empty. If the header's next pointer points back to itself, there is no data node.

For a non-empty list:

```c
temp = head->next;
head->next = temp->next;
temp->next->prev = head;
free(temp);
```

1. Store the first node in `temp`.
2. Make the header point to the second node.
3. Make the second node's `prev` point back to the header.
4. Release the deleted node's memory.

Example:

```text
Before: HEAD <-> 10 <-> 20 <-> 30 <-> HEAD
After:  HEAD <-> 20 <-> 30 <-> HEAD
```

### E. Delete rear

```c
if (head->prev == head)
```

This checks whether the list is empty. In a circular doubly linked list, `head->prev` points to the last node.

For a non-empty list:

```c
temp = head->prev;
temp->prev->next = head;
head->prev = temp->prev;
free(temp);
```

1. Store the last node in `temp`.
2. Make the previous node point forward to the header.
3. Make the header's `prev` point to the new last node.
4. Free the old last node.

These statements also handle a list containing only one data node: both header links become self-links again.

Example:

```text
Before: HEAD <-> 10 <-> 20 <-> 30 <-> HEAD
After:  HEAD <-> 10 <-> 20 <-> HEAD
```

### F. Search by position

```c
struct Node *temp = head->next;
int i = 1;
```

Start from the first data node. Positions begin at 1.

```c
while (temp != head && i < pos)
{
    temp = temp->next;
    i++;
}
```

The loop moves one node forward and increases the position counter until the required position is reached or the header is reached.

```c
if (temp == head)
    printf("Invalid position. Node not found.\n");
else
    printf("Element at position %d: %d\n", pos, temp->data);
```

If `temp` reaches the header, the requested position does not exist. Otherwise, the value is printed. Searching does not modify the list.

### G. Display function

```c
struct Node *temp = head->next;
while (temp != head)
{
    printf("%d <-> ", temp->data);
    temp = temp->next;
}
printf("HEAD\n");
```

Traversal begins at the first data node and stops when it reaches the header again. It does not stop at `NULL` because this is a circular list.

### H. Menu and memory cleanup

The `do-while` loop repeatedly displays the menu. The `switch` statement calls the selected operation. After choices 1–4, `display()` prints the current list.

When the user selects Exit, the final `while` loop frees all remaining data nodes. Finally, `free(head)` releases the header node.

## 9. Algorithm

1. Start.
2. Define a node containing `data`, `prev`, and `next`.
3. Allocate a header node.
4. Set the header's `next` and `prev` pointers to itself.
5. Display the menu and read the user's choice.
6. If the choice is **Insert by order**:
   - Read the value.
   - Allocate a new node and store the value.
   - Traverse from the first node until reaching the first value greater than the new value or the header.
   - Insert the new node before that position by updating all four links.
7. If the choice is **Delete rear**:
   - If the list is empty, display a message.
   - Otherwise, store the last node, connect its previous node to the header, update the header's `prev`, and free the last node.
8. If the choice is **Delete front**:
   - If the list is empty, display a message.
   - Otherwise, store the first node, connect the header to the second node, update the second node's `prev`, and free the first node.
9. If the choice is **Search by position**:
   - Read the position.
   - If it is less than 1, display an invalid-position message.
   - Otherwise, traverse from the first node while counting positions.
   - If the header is reached before the requested position, report that the node was not found; otherwise, print its value.
10. After each operation from choices 1–4, display the list.
11. Repeat until the user selects Exit.
12. Free all remaining data nodes and then free the header node.
13. Stop.

## 10. Dry Run

Perform these operations:

1. Insert `30`.
2. Insert `10`.
3. Insert `20`.
4. Search position `2`.
5. Delete front.
6. Delete rear.

| Step | Operation | List after operation |
| --- | --- | --- |
| 0 | Initialize | `HEAD` (empty; header points to itself) |
| 1 | Insert 30 | `HEAD <-> 30 <-> HEAD` |
| 2 | Insert 10 | `HEAD <-> 10 <-> 30 <-> HEAD` |
| 3 | Insert 20 | `HEAD <-> 10 <-> 20 <-> 30 <-> HEAD` |
| 4 | Search position 2 | Value is `20`; list unchanged. |
| 5 | Delete front | `HEAD <-> 20 <-> 30 <-> HEAD` |
| 6 | Delete rear | `HEAD <-> 20 <-> HEAD` |

**Search dry run at position 2:**

| Iteration | `temp->data` | `i` | Action |
| --- | ---: | ---: | --- |
| Start | 10 | 1 | Start at first node. |
| Next | 20 | 2 | Move to next node; position reached. |
| Finish | 20 | 2 | Print 20. |

**Final list:** `HEAD <-> 20 <-> HEAD`.

## 11. Important DSA Concepts

- **Doubly linked list:** Each node contains links to both the previous and next nodes.
- **Circular linked list:** The last node links back to the beginning instead of storing `NULL`.
- **Header node:** A special node that simplifies insertion and deletion at the boundaries. It is not treated as a data element.
- **Pointers:** `prev` and `next` store addresses of neighboring nodes.
- **Dynamic memory allocation:** `malloc()` creates nodes at runtime.
- **Memory deallocation:** `free()` releases deleted nodes and the header at program exit.
- **Ordered insertion:** New values are placed so that the list remains in ascending order.
- **Traversal:** A temporary pointer visits nodes one by one.
- **Searching by position:** A counter identifies the requested node.

## 12. Time and Space Complexity

Let `n` be the number of data nodes.

| Operation | Best case | Average case | Worst case |
| --- | --- | --- | --- |
| Insert by order | O(1) | O(n) | O(n) |
| Delete rear | O(1) | O(1) | O(1) |
| Delete front | O(1) | O(1) | O(1) |
| Search by position | O(1) | O(n) | O(n) |
| Display | O(n) | O(n) | O(n) |

**Explanation:**
- Ordered insertion may need to examine all nodes to find the correct place.
- Rear deletion is O(1) because the header's `prev` directly points to the last node.
- Front deletion is O(1) because the header's `next` directly points to the first node.
- Searching by position may traverse up to all `n` nodes.
- Display visits every data node.

**Space complexity:** O(n) for `n` data nodes, plus O(1) space for the header and a fixed number of pointer variables.

## 13. Compilation and Execution

**Linux / macOS:**

```bash
gcc student.c -o output
./output
```

**Windows (Command Prompt with GCC):**

```bash
gcc student.c -o output.exe
output.exe
```

## 14. Important Viva Questions

**1. What is a circular doubly linked list?**  
A linked list in which each node has `prev` and `next` pointers, and the last and first nodes are connected in a circle.

**2. What is the purpose of the header node?**  
It is a special starting node that simplifies insertion and deletion. It does not store a normal list element.

**3. Why does the program use four link updates during insertion?**  
To connect the new node with both its previous and next nodes in both directions.

**4. Why is rear deletion O(1) in this program?**  
Because `head->prev` directly gives the last node, and its previous node can be linked to the header without traversal.

**5. What is the worst-case time complexity of searching by position?**  
O(n), because the program may traverse all nodes to reach the requested position.

## 15. Important Exam Points

| Important statement / function | Purpose |
| --- | --- |
| `head->next = head; head->prev = head;` | Initializes an empty circular header list. |
| `temp != head` | Detects the end of one circular traversal. |
| `insertByOrder(value)` | Finds the sorted location and inserts a node. |
| `newNode->next = temp;` | Connects the new node to its next node. |
| `newNode->prev = temp->prev;` | Connects the new node to its previous node. |
| `temp->prev->next = newNode;` | Updates the previous node's next link. |
| `temp->prev = newNode;` | Updates the next node's previous link. |
| `deleteFront()` | Removes the first data node. |
| `deleteRear()` | Removes the last data node. |
| `searchByPosition(pos)` | Finds and prints the value at a 1-based position. |
| `malloc()` and `free()` | Allocate and release node memory. |
| Header node | Avoids separate insertion/deletion link logic at the ends. |
