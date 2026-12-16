# Program 14 – Binary Search Tree Traversals

## 1. Practical Question

Develop a menu driven program to construct Binary Search tree and traverse in In-order, Pre-order and Post-order.

## 2. Aim

To construct a Binary Search Tree (BST) by inserting values and perform In-order, Pre-order, and Post-order traversals.

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
};

/* Create one new tree node */
struct Node *createNode(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

/* Insert a value in its correct BST position */
struct Node *insert(struct Node *root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        printf("Duplicate values are not allowed.\n");

    return root;
}

/* Left, Root, Right */
void inorder(struct Node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

/* Root, Left, Right */
void preorder(struct Node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

/* Left, Right, Root */
void postorder(struct Node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

/* Release all dynamically allocated nodes */
void freeTree(struct Node *root)
{
    if (root != NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main()
{
    struct Node *root = NULL;
    int choice, value;

    do
    {
        printf("\n--- Binary Search Tree ---");
        printf("\n1. Insert");
        printf("\n2. In-order Traversal");
        printf("\n3. Pre-order Traversal");
        printf("\n4. Post-order Traversal");
        printf("\n5. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                {
                    printf("In-order: ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 3:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                {
                    printf("Pre-order: ");
                    preorder(root);
                    printf("\n");
                }
                break;

            case 4:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                {
                    printf("Post-order: ");
                    postorder(root);
                    printf("\n");
                }
                break;

            case 5:
                freeTree(root);
                printf("Program ended.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
```

## 4. Sample Input and Output

```text
--- Binary Search Tree ---
1. Insert
2. In-order Traversal
3. Pre-order Traversal
4. Post-order Traversal
5. Exit
Enter choice: 1
Enter value: 50

--- Binary Search Tree ---
Enter choice: 1
Enter value: 30

--- Binary Search Tree ---
Enter choice: 1
Enter value: 70

--- Binary Search Tree ---
Enter choice: 1
Enter value: 20

--- Binary Search Tree ---
Enter choice: 1
Enter value: 40

--- Binary Search Tree ---
Enter choice: 2
In-order: 20 30 40 50 70

--- Binary Search Tree ---
Enter choice: 3
Pre-order: 50 30 20 40 70

--- Binary Search Tree ---
Enter choice: 4
Post-order: 20 40 30 70 50

--- Binary Search Tree ---
Enter choice: 5
Program ended.
```

## 5. Program Explanation

The program creates tree nodes dynamically. Each smaller value is placed in the left subtree and each larger value in the right subtree. The menu allows insertion and the three standard depth-first traversals. Duplicate values are ignored, and all allocated nodes are freed before exit.

## 6. Header Files

| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Provides `malloc()`, `free()`, and `exit()` for memory management. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| -------- | --------- | ------- |
| `root` | `struct Node *` | Pointer to the root node of the BST. |
| `newNode` | `struct Node *` | Pointer to a newly allocated node. |
| `data` | `int` | Value stored in a tree node. |
| `left` | `struct Node *` | Points to the left child. |
| `right` | `struct Node *` | Points to the right child. |
| `choice` | `int` | Stores the menu choice. |
| `value` | `int` | Value entered for insertion. |

## 8. Logic Explanation

### A. Node structure

`struct Node` stores three fields: `data`, `left`, and `right`. The two pointers connect a node to its left and right children. A node with no children has both pointers set to `NULL`.

### B. Creating a node

`createNode(value)` requests memory using `malloc(sizeof(struct Node))`. It checks for allocation failure, stores the value, sets both child pointers to `NULL`, and returns the new node's address.

### C. Insertion in the BST

`insert(root, value)` uses recursion:

1. If `root == NULL`, the correct empty position is found, so a new node is created.
2. If `value < root->data`, insertion continues in the left subtree.
3. If `value > root->data`, insertion continues in the right subtree.
4. If the values are equal, the program prints a duplicate message and does not insert another node.
5. The function returns `root` so the parent keeps the correct child link.

Example: Insert `50, 30, 70`.

| Value | Comparison | Position |
| ----- | ---------- | -------- |
| 50 | Tree is empty | Root |
| 30 | 30 < 50 | Left of 50 |
| 70 | 70 > 50 | Right of 50 |

### D. Three traversals

A traversal visits every node once, but the order differs.

- **In-order:** `Left → Root → Right`. For a BST, this prints values in ascending order.
- **Pre-order:** `Root → Left → Right`. The root is printed before its subtrees.
- **Post-order:** `Left → Right → Root`. The root is printed after its subtrees.

Each traversal checks `root != NULL` before accessing a node. This base condition stops recursion at an empty child.

### E. Menu and memory release

The `do-while` loop repeatedly displays the menu. `switch` calls the selected operation. When the user chooses Exit, `freeTree(root)` visits the left and right subtrees and then frees the current node. This post-order freeing prevents losing access to child nodes before releasing them.

## 9. Algorithm

1. Start with `root = NULL`.
2. Display the menu until Exit is selected.
3. For Insert, read a value and call `insert(root, value)`.
4. In `insert`, create a node at an empty position; otherwise compare the value and move left or right recursively.
5. For In-order, call `inorder(root)` and visit Left, Root, Right.
6. For Pre-order, call `preorder(root)` and visit Root, Left, Right.
7. For Post-order, call `postorder(root)` and visit Left, Right, Root.
8. If the tree is empty, display the empty-tree message.
9. On Exit, free all nodes using `freeTree(root)` and stop.

## 10. Dry Run

Insert the values `50, 30, 70, 20, 40`.

Tree formed:

```text
       50
      /  \\
    30    70
   /  \\
 20   40
```

| Step | Operation | Tree / traversal result |
| ---- | --------- | ----------------------- |
| 1 | Insert 50 | 50 becomes root |
| 2 | Insert 30 | 30 becomes left child of 50 |
| 3 | Insert 70 | 70 becomes right child of 50 |
| 4 | Insert 20 | 20 becomes left child of 30 |
| 5 | Insert 40 | 40 becomes right child of 30 |
| 6 | In-order | 20, 30, 40, 50, 70 |
| 7 | Pre-order | 50, 30, 20, 40, 70 |
| 8 | Post-order | 20, 40, 30, 70, 50 |

## 11. Important DSA Concepts

1. **Binary Tree:** A tree in which each node has at most two children.
2. **Binary Search Tree:** A binary tree where smaller values go left and larger values go right.
3. **Node:** A structure containing data and pointers to child nodes.
4. **Pointer links:** `left` and `right` store addresses of child nodes.
5. **Dynamic memory allocation:** `malloc()` creates nodes while the program runs; `free()` releases them.
6. **Recursion:** A function calls itself to process a subtree.
7. **Depth-first traversal:** In-order, Pre-order, and Post-order explore subtrees recursively.

## 12. Time and Space Complexity

Let `n` be the number of nodes and `h` be the height of the tree.

| Operation | Best case | Average case | Worst case |
| --------- | --------- | ------------ | ---------- |
| Insert one value | `O(1)` | `O(log n)` for a reasonably balanced BST | `O(n)` for a skewed BST |
| In-order traversal | `O(n)` | `O(n)` | `O(n)` |
| Pre-order traversal | `O(n)` | `O(n)` | `O(n)` |
| Post-order traversal | `O(n)` | `O(n)` | `O(n)` |

- Each traversal visits every node exactly once, so its time is `O(n)`.
- The tree itself uses `O(n)` space.
- Recursive insertion/traversal uses call-stack space `O(h)`: `O(log n)` for a balanced tree and `O(n)` for a skewed tree.
- `freeTree()` also takes `O(n)` time to release all nodes.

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

**1. What is a Binary Search Tree?**  
A binary tree where values smaller than a node are placed left and larger values are placed right.

**2. Why does In-order traversal of a BST give sorted output?**  
It visits the left subtree, then the node, then the right subtree.

**3. What is the order of Pre-order traversal?**  
Root, Left, Right.

**4. What is the order of Post-order traversal?**  
Left, Right, Root.

**5. What is the worst-case time complexity of BST insertion?**  
`O(n)` when the tree becomes skewed, like a linked list.

## 15. Important Exam Points

| Remember | Key point |
| -------- | --------- |
| BST rule | Smaller → Left; Larger → Right |
| Empty position | `if (root == NULL)` creates the node |
| Node creation | `malloc(sizeof(struct Node))` |
| In-order | Left → Root → Right; sorted output |
| Pre-order | Root → Left → Right |
| Post-order | Left → Right → Root |
| Recursion base case | `root == NULL` |
| Memory cleanup | `freeTree(root)` frees every node |
