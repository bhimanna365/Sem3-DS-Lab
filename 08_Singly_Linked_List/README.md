# DSA Practical – Program 8: Singly Linked List

## 1. Practical Question

Implement single (circular or Non-circular) linked list to perform the following operations:

i) Insert by position  
ii) Delete rear  
iii) Delete Front  
iv) Search for an item by value  

Display the list contents after each operation.

## 2. Aim

To implement a non-circular singly linked list in C and perform insertion by position, deletion at the rear, deletion at the front, and searching by value. Display the list after every operation.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void display()
{
    struct Node *temp = head;

    if (head == NULL)
    {
        printf("List is empty.\\n");
        return;
    }

    printf("List: ");
    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\\n");
}

void insertByPosition(int value, int pos)
{
    struct Node *newNode, *temp;
    int i;

    if (pos < 1)
    {
        printf("Invalid position.\\n");
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed.\\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (pos == 1)
    {
        newNode->next = head;
        head = newNode;
        printf("%d inserted at position %d.\\n", value, pos);
        return;
    }

    temp = head;
    for (i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Invalid position.\\n");
        free(newNode);
        return;
    }

    newNode->next = temp->next;
    temp->next = newNode;
    printf("%d inserted at position %d.\\n", value, pos);
}

void deleteFront()
{
    struct Node *temp;

    if (head == NULL)
    {
        printf("List is empty. Nothing to delete.\\n");
        return;
    }

    temp = head;
    head = head->next;
    printf("Deleted element: %d\\n", temp->data);
    free(temp);
}

void deleteRear()
{
    struct Node *temp, *prev;

    if (head == NULL)
    {
        printf("List is empty. Nothing to delete.\\n");
        return;
    }

    if (head->next == NULL)
    {
        printf("Deleted element: %d\\n", head->data);
        free(head);
        head = NULL;
        return;
    }

    temp = head;
    while (temp->next != NULL)
    {
        prev = temp;
        temp = temp->next;
    }

    printf("Deleted element: %d\\n", temp->data);
    prev->next = NULL;
    free(temp);
}

void searchValue(int key)
{
    struct Node *temp = head;
    int pos = 1;

    while (temp != NULL)
    {
        if (temp->data == key)
        {
            printf("%d found at position %d.\\n", key, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }

    printf("%d not found in the list.\\n", key);
}

int main()
{
    int choice, value, pos;

    do
    {
        printf("\\n--- Singly Linked List ---\\n");
        printf("1. Insert by position\\n");
        printf("2. Delete rear\\n");
        printf("3. Delete front\\n");
        printf("4. Search by value\\n");
        printf("5. Exit\\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                printf("Enter position (starting from 1): ");
                scanf("%d", &pos);
                insertByPosition(value, pos);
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
                printf("Enter value to search: ");
                scanf("%d", &value);
                searchValue(value);
                display();
                break;

            case 5:
                printf("Exiting program.\\n");
                break;

            default:
                printf("Invalid choice.\\n");
                break;
        }
    } while (choice != 5);

    return 0;
}
```

## 4. Sample Input and Output

**Sample input (choices and values):**
- Insert `10` at position `1`
- Insert `20` at position `2`
- Insert `15` at position `2`
- Search for `20`
- Delete front
- Delete rear
- Exit

**Sample execution:**

```text
--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 1
Enter value: 10
Enter position (starting from 1): 1
10 inserted at position 1.
List: 10 -> NULL

--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 1
Enter value: 20
Enter position (starting from 1): 2
20 inserted at position 2.
List: 10 -> 20 -> NULL

--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 1
Enter value: 15
Enter position (starting from 1): 2
15 inserted at position 2.
List: 10 -> 15 -> 20 -> NULL

--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 4
Enter value to search: 20
20 found at position 3.
List: 10 -> 15 -> 20 -> NULL

--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 3
Deleted element: 10
List: 15 -> 20 -> NULL

--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 2
Deleted element: 20
List: 15 -> NULL

--- Singly Linked List ---
1. Insert by position
2. Delete rear
3. Delete front
4. Search by value
5. Exit
Enter your choice: 5
Exiting program.
```

## 5. Program Explanation

This program creates a **non-circular singly linked list**. Each node stores an integer and the address of the next node. The `head` pointer stores the address of the first node.

The menu allows the user to:
1. Insert a new value at a specified position.
2. Delete the last node.
3. Delete the first node.
4. Search for a value and report its position.

After each of these operations, `display()` prints the current list. The final node points to `NULL`, which marks the end of this non-circular list.

## 6. Header Files

| Header file | Why it is used |
| --- | --- |
| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()` to allocate memory and `free()` to release memory. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| --- | --- | --- |
| `head` | `struct Node *` | Points to the first node of the linked list. |
| `data` | `int` | Stores the integer value in a node. |
| `next` | `struct Node *` | Stores the address of the next node. |
| `newNode` | `struct Node *` | Points to the newly allocated node during insertion. |
| `temp` | `struct Node *` | Traverses the list or temporarily stores a node to be deleted. |
| `prev` | `struct Node *` | Stores the node before the last node during rear deletion. |
| `value` | `int` | Stores the value to insert or search for. |
| `pos` | `int` | Stores the insertion position; positions start from 1. |
| `key` | `int` | Value to be searched in the list. |
| `i` | `int` | Controls the insertion traversal loop. |
| `choice` | `int` | Stores the user's menu choice. |

## 8. Logic Explanation

### A. Structure of a node

```c
struct Node
{
    int data;
    struct Node *next;
};
```

Each node has two parts:

| Part | Stores |
| --- | --- |
| `data` | The integer value |
| `next` | Address of the next node |

For example, the list `10 -> 20 -> NULL` is stored as:

```text
head
 |
 v
+------+------+\     +------+------+
|  10  | next |---->|  20  | NULL |
+------+------+     +------+------+
```

`head` points to the first node. The last node's `next` is `NULL`.

### B. Head pointer

```c
struct Node *head = NULL;
```

At the beginning, the list is empty, so `head` is `NULL`. When the first node is inserted, `head` is updated to point to it.

### C. Display function

```c
struct Node *temp = head;
while (temp != NULL)
{
    printf("%d -> ", temp->data);
    temp = temp->next;
}
```

- `temp` starts at the first node.
- The loop continues until `temp` becomes `NULL`.
- Each node's data is printed.
- `temp = temp->next` moves to the next node.

The `if (head == NULL)` condition handles an empty list.

### D. Insert by position

The function first creates a new node using:

```c
newNode = (struct Node *)malloc(sizeof(struct Node));
```

`malloc()` requests enough memory for one node. The returned address is stored in `newNode`. The program checks whether allocation succeeded.

Then:

```c
newNode->data = value;
newNode->next = NULL;
```

The value is stored in the new node, and its next pointer is initially set to `NULL`.

**Case 1: Insert at position 1**

```c
newNode->next = head;
head = newNode;
```

The new node points to the old first node. Then `head` is changed to the new node.

Example: insert `5` at position 1 in `10 -> 20 -> NULL`.

```text
Before: 10 -> 20 -> NULL
After:   5 -> 10 -> 20 -> NULL
```

**Case 2: Insert at a position greater than 1**

```c
temp = head;
for (i = 1; i < pos - 1 && temp != NULL; i++)
    temp = temp->next;
```

This loop moves `temp` to the node just before the required position.

Then the two link updates are important:

```c
newNode->next = temp->next;
temp->next = newNode;
```

First, the new node is connected to the node that was originally after `temp`. Next, `temp` is connected to the new node.

Example: insert `15` at position 2.

```text
Before: 10 -> 20 -> NULL
After:  10 -> 15 -> 20 -> NULL
```

If the requested position is beyond the allowed range, the function prints an error and calls `free(newNode)` so the unused allocated memory is not wasted.

### E. Delete front

```c
if (head == NULL)
```

This checks whether the list is empty. If it is empty, there is nothing to delete.

For a non-empty list:

```c
temp = head;
head = head->next;
free(temp);
```

- Save the first node's address in `temp`.
- Move `head` to the second node.
- Release the old first node's memory using `free()`.

Example:

```text
Before: 10 -> 20 -> 30 -> NULL
After:       20 -> 30 -> NULL
```

### F. Delete rear

There are three cases.

**Case 1: Empty list**

If `head == NULL`, no node can be deleted.

**Case 2: Only one node**

```c
if (head->next == NULL)
{
    free(head);
    head = NULL;
    return;
}
```

The only node is released, and `head` becomes `NULL`.

**Case 3: More than one node**

```c
temp = head;
while (temp->next != NULL)
{
    prev = temp;
    temp = temp->next;
}
```

The loop moves `temp` to the last node and keeps `prev` at the node before it.

```c
prev->next = NULL;
free(temp);
```

The previous node becomes the last node by pointing to `NULL`. Then the old last node is released.

Example:

```text
Before: 10 -> 20 -> 30 -> NULL
After:  10 -> 20 -> NULL
```

### G. Search by value

```c
struct Node *temp = head;
int pos = 1;
```

Start at the first node and assume its position is 1.

```c
while (temp != NULL)
{
    if (temp->data == key)
    {
        printf("%d found at position %d.\\n", key, pos);
        return;
    }
    temp = temp->next;
    pos++;
}
```

- Compare the current node's data with the search value (`key`).
- If equal, print its position and stop the function using `return`.
- Otherwise, move to the next node and increase the position.
- If the loop ends, the value is not present.

Searching does not change the list.

### H. Menu in `main()`

The `do-while` loop repeatedly displays the menu. `switch (choice)` calls the function for the selected operation. After choices 1–4, `display()` shows the updated list. Choice 5 exits the loop.

## 9. Algorithm

1. Start.
2. Define a node with an integer data field and a pointer to the next node.
3. Initialize `head = NULL`.
4. Display the menu and read the user's choice.
5. If the choice is **Insert by position**:
   - Read the value and position.
   - Allocate a new node and store the value.
   - If position is 1, link the new node before the current head and update `head`.
   - Otherwise, move to the node before the required position and adjust the links.
   - If the position is invalid, release the unused new node.
6. If the choice is **Delete rear**:
   - If the list is empty, display a message.
   - If only one node exists, free it and set `head = NULL`.
   - Otherwise, traverse to the last node, make the previous node point to `NULL`, and free the last node.
7. If the choice is **Delete front**:
   - If the list is empty, display a message.
   - Otherwise, store the first node temporarily, move `head` to the next node, and free the old first node.
8. If the choice is **Search by value**, traverse the list and compare each node's data with the search value.
9. After each operation from choices 1–4, display the list.
10. Repeat the menu until the user selects Exit.
11. Stop.

## 10. Dry Run

Consider these operations in order:

1. Insert `10` at position 1.
2. Insert `20` at position 2.
3. Insert `15` at position 2.
4. Search for `20`.
5. Delete front.
6. Delete rear.

| Step | Operation | List after operation | Explanation |
| --- | --- | --- | --- |
| 0 | Initial state | `NULL` (empty) | `head = NULL` |
| 1 | Insert 10 at position 1 | `10 -> NULL` | New node becomes `head`. |
| 2 | Insert 20 at position 2 | `10 -> 20 -> NULL` | 20 is linked after 10. |
| 3 | Insert 15 at position 2 | `10 -> 15 -> 20 -> NULL` | 15 is linked between 10 and 20. |
| 4 | Search 20 | `10 -> 15 -> 20 -> NULL` | 20 is found at position 3; list is unchanged. |
| 5 | Delete front | `15 -> 20 -> NULL` | Node containing 10 is freed. |
| 6 | Delete rear | `15 -> NULL` | Node containing 20 is freed. |

**Insertion link update at step 3:**

| Statement | Result |
| --- | --- |
| `newNode->next = temp->next;` | 15 points to 20. |
| `temp->next = newNode;` | 10 points to 15. |

Final list: `15 -> NULL`.

## 11. Important DSA Concepts

- **Singly linked list:** A collection of nodes where each node points to the next node.
- **Node:** A structure containing data and a pointer to the next node.
- **Head pointer:** Stores the address of the first node.
- **Dynamic memory allocation:** `malloc()` creates nodes while the program runs.
- **Pointer traversal:** A temporary pointer moves from one node to another.
- **Insertion:** A node is added by changing links.
- **Deletion:** A node is unlinked and its memory is released using `free()`.
- **Searching:** Nodes are checked one by one until the value is found or the list ends.
- **Non-circular list:** The final node points to `NULL`.

## 12. Time and Space Complexity

Let `n` be the number of nodes in the list.

| Operation | Best case | Average case | Worst case |
| --- | --- | --- | --- |
| Insert by position | O(1) | O(n) | O(n) |
| Delete rear | O(1) | O(n) | O(n) |
| Delete front | O(1) | O(1) | O(1) |
| Search by value | O(1) | O(n) | O(n) |
| Display | O(n) | O(n) | O(n) |

**Why:**
- Insertion at position 1 takes constant time. Other positions may require traversal.
- Rear deletion needs traversal to find the last node, except when there is only one node.
- Front deletion changes the head pointer directly.
- Search may check every node.
- Display visits every node.

**Space complexity:** O(n) for storing `n` nodes. Each node requires memory for its data and next pointer. The extra pointer variables use O(1) auxiliary space.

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

**1. What is a singly linked list?**  
A linked list in which each node stores data and the address of the next node.

**2. What does `head` store?**  
The address of the first node. It is `NULL` when the list is empty.

**3. Why are `malloc()` and `free()` used?**  
`malloc()` allocates memory for a new node, and `free()` releases memory when a node is deleted.

**4. How does the program insert a node at a given position?**  
It reaches the node before that position and changes two links to connect the new node.

**5. What is the worst-case time complexity of searching in this linked list?**  
O(n), because the program may have to visit every node.

## 15. Important Exam Points

| Remember this | Purpose |
| --- | --- |
| `struct Node` | Defines the data and next pointer of each node. |
| `struct Node *head = NULL;` | Initializes an empty list. |
| `malloc(sizeof(struct Node))` | Allocates memory for a new node. |
| `newNode->next = head; head = newNode;` | Inserts at the front (position 1). |
| `newNode->next = temp->next; temp->next = newNode;` | Inserts after the previous node. |
| `head = head->next; free(temp);` | Deletes the front node. |
| `prev->next = NULL; free(temp);` | Deletes the rear node. |
| `temp = temp->next;` | Moves to the next node. |
| `temp->data == key` | Checks whether the search value is found. |
| `display()` | Prints all nodes from head to `NULL`. |
| `free()` | Prevents deleted nodes from occupying memory. |
| Non-circular linked list | Last node points to `NULL`. |
