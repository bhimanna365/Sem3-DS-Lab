# Program 15 – Graph Traversal Using DFS and BFS

## 1. Practical Question

Develop a menu driven program to implement Graph traversal techniques (DFS and BFS).

## 2. Aim

To represent an undirected graph using an adjacency matrix and traverse it using Depth First Search (DFS) and Breadth First Search (BFS).

## 3. Program

```c
#include <stdio.h>
#include <stdlib.h>

#define MAX 50

int graph[MAX][MAX];
int visited[MAX];
int n;

/* Depth First Search: visit a vertex, then its unvisited neighbours */
void DFS(int vertex)
{
    int i;

    visited[vertex] = 1;
    printf("%d ", vertex);

    for (i = 0; i < n; i++)
    {
        if (graph[vertex][i] == 1 && visited[i] == 0)
            DFS(i);
    }
}

/* Breadth First Search using an array as a queue */
void BFS(int start)
{
    int queue[MAX], front = 0, rear = 0;
    int i, vertex;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear)
    {
        vertex = queue[front++];
        printf("%d ", vertex);

        for (i = 0; i < n; i++)
        {
            if (graph[vertex][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

/* Display the adjacency matrix */
void displayGraph(void)
{
    int i, j;

    printf("\nAdjacency Matrix:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", graph[i][j]);
        printf("\n");
    }
}

int main()
{
    int i, j, edges, u, v, choice, start;

    printf("Enter number of vertices (1-%d): ", MAX);
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    /* Initially, there are no edges */
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            graph[i][j] = 0;

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter each edge as two vertex numbers (0 to %d):\n", n - 1);
    for (i = 0; i < edges; i++)
    {
        scanf("%d%d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n)
        {
            printf("Invalid edge. Enter valid vertex numbers.\n");
            i--;
        }
        else
        {
            graph[u][v] = 1;
            graph[v][u] = 1; /* Undirected graph */
        }
    }

    do
    {
        printf("\n--- Graph Traversal ---");
        printf("\n1. Display Graph");
        printf("\n2. DFS");
        printf("\n3. BFS");
        printf("\n4. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayGraph();
                break;

            case 2:
                printf("Enter starting vertex: ");
                scanf("%d", &start);

                if (start < 0 || start >= n)
                    printf("Invalid starting vertex.\n");
                else
                {
                    for (i = 0; i < n; i++)
                        visited[i] = 0;

                    printf("DFS: ");
                    DFS(start);
                    printf("\n");
                }
                break;

            case 3:
                printf("Enter starting vertex: ");
                scanf("%d", &start);

                if (start < 0 || start >= n)
                    printf("Invalid starting vertex.\n");
                else
                {
                    printf("BFS: ");
                    BFS(start);
                    printf("\n");
                }
                break;

            case 4:
                printf("Program ended.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
```

## 4. Sample Input and Output

```text
Enter number of vertices (1-50): 5
Enter number of edges: 5
Enter each edge as two vertex numbers (0 to 4):
0 1
0 2
1 3
1 4
2 4

--- Graph Traversal ---
1. Display Graph
2. DFS
3. BFS
4. Exit
Enter choice: 1

Adjacency Matrix:
0 1 1 0 0
1 0 0 1 1
1 0 0 0 1
0 1 0 0 0
0 1 1 0 0

--- Graph Traversal ---
Enter choice: 2
Enter starting vertex: 0
DFS: 0 1 3 4 2

--- Graph Traversal ---
Enter choice: 3
Enter starting vertex: 0
BFS: 0 1 2 3 4

--- Graph Traversal ---
Enter choice: 4
Program ended.
```

## 5. Program Explanation

The program reads the number of vertices and edges, builds an undirected graph, and provides a menu to display the adjacency matrix or perform DFS and BFS from a chosen starting vertex. Vertices are numbered from 0 to n-1.

## 6. Header Files

| `stdio.h` | Provides `printf()` and `scanf()` for input and output. |
| `stdlib.h` | Included for standard utility support; this version uses fixed-size arrays and does not require dynamic allocation. |

## 7. Variables Explanation

| Variable | Data Type | Purpose |
| -------- | --------- | ------- |
| `graph` | `int[MAX][MAX]` | Adjacency matrix representing edges. |
| `visited` | `int[MAX]` | Marks vertices already visited. |
| `n` | `int` | Number of vertices in the graph. |
| `edges` | `int` | Number of edges entered. |
| `u`, `v` | `int` | Endpoints of an edge. |
| `i`, `j` | `int` | Loop counters. |
| `choice` | `int` | Selected menu operation. |
| `start` | `int` | Starting vertex for traversal. |
| `queue` | `int[MAX]` | Array used as the BFS queue. |
| `front`, `rear` | `int` | Queue deletion and insertion indexes. |
| `vertex` | `int` | Current vertex being processed. |

## 8. Logic Explanation

### A. Graph representation

The graph is stored in `graph[MAX][MAX]`, an adjacency matrix. `graph[i][j]` is 1 if an edge connects vertices `i` and `j`; otherwise it is 0.

For this program the graph is **undirected**, so each edge `(u, v)` is stored in both positions:

```c
graph[u][v] = 1;
graph[v][u] = 1;
```

All matrix entries are initially set to zero. Vertex numbers range from `0` to `n-1`.

### B. Visited array

`visited[i]` is 0 when vertex `i` has not been visited and 1 after it has been visited. This prevents repeated visits and infinite cycling in graphs that contain cycles. The array is reset before each traversal.

### C. Depth First Search (DFS)

DFS explores one path as deeply as possible before returning to another branch.

The function performs these steps:

1. Mark the current vertex as visited.
2. Print the current vertex.
3. Scan all possible neighbours using the `for` loop.
4. If an edge exists and the neighbour is unvisited, call `DFS(i)` recursively.

For the sample graph starting at 0, one possible order is `0 1 3 4 2`. The exact order depends on the order in which neighbours are scanned; here the program scans vertices from low to high.

### D. Breadth First Search (BFS)

BFS visits vertices level by level and uses a queue:

1. Reset all visited values to 0.
2. Mark the start vertex visited and enqueue it.
3. While the queue is not empty (`front < rear`), dequeue a vertex and print it.
4. Scan its neighbours.
5. For each adjacent unvisited vertex, mark it visited immediately and enqueue it.

Marking a vertex when it is enqueued prevents adding the same vertex multiple times.

### E. Menu

The `do-while` loop repeats the menu. `switch` selects graph display, DFS, BFS, or Exit. Before DFS or BFS, the program checks that the start vertex is within `0` to `n-1`.

## 9. Algorithm

1. Read the number of vertices and validate that it is between 1 and 50.
2. Set every adjacency matrix entry to 0.
3. Read the number of edges.
4. For every edge, read endpoints `u` and `v`; validate them and set `graph[u][v]` and `graph[v][u]` to 1.
5. Display the menu repeatedly.
6. For Display, print the adjacency matrix.
7. For DFS, validate the start vertex, reset `visited`, and call `DFS(start)`.
8. In DFS, mark and print the current vertex, then recursively visit every adjacent unvisited vertex.
9. For BFS, validate the start vertex and call `BFS(start)`.
10. In BFS, reset `visited`, enqueue the start vertex, then repeatedly dequeue and enqueue its unvisited neighbours.
11. Stop when Exit is selected.

## 10. Dry Run

Sample graph edges: `(0,1), (0,2), (1,3), (1,4), (2,4)`.

Adjacency matrix:

```text
  0 1 2 3 4
0 0 1 1 0 0
1 1 0 0 1 1
2 1 0 0 0 1
3 0 1 0 0 0
4 0 1 1 0 0
```

**DFS starting at 0**

| Step | Current vertex | Newly visited neighbour | Printed order |
| ---- | -------------- | ----------------------- | ------------- |
| 1 | 0 | 1 | 0 |
| 2 | 1 | 3 | 0, 1 |
| 3 | 3 | None | 0, 1, 3 |
| 4 | Return to 1 | 4 | 0, 1, 3, 4 |
| 5 | 4 | 2 | 0, 1, 3, 4, 2 |
| 6 | 2 | None | 0, 1, 3, 4, 2 |

**BFS starting at 0**

| Step | Dequeued vertex | Newly enqueued neighbours | Queue after processing |
| ---- | --------------- | ------------------------- | ---------------------- |
| 1 | 0 | 1, 2 | 1, 2 |
| 2 | 1 | 3, 4 | 2, 3, 4 |
| 3 | 2 | None (4 already visited) | 3, 4 |
| 4 | 3 | None | 4 |
| 5 | 4 | None | Empty |

BFS output: `0 1 2 3 4`.

## 11. Important DSA Concepts

1. **Graph:** A collection of vertices (nodes) and edges (connections).
2. **Undirected graph:** An edge can be followed in either direction.
3. **Adjacency matrix:** A 2D array in which 1 indicates an edge and 0 indicates no edge.
4. **DFS:** Depth First Search explores a path deeply before backtracking; this implementation uses recursion.
5. **BFS:** Breadth First Search visits neighbours level by level; this implementation uses a queue.
6. **Visited array:** Prevents processing a vertex more than once.
7. **Queue:** BFS uses FIFO order: first enqueued, first processed.
8. **Recursion:** DFS calls itself to continue exploring unvisited neighbours.

## 12. Time and Space Complexity

Let `V` be the number of vertices and `E` the number of edges.

| Operation | Time complexity in this adjacency-matrix program |
| --------- | -------------------------------------------------- |
| Build matrix | `O(V^2 + E)` because the matrix is initialized and each edge is entered |
| Display matrix | `O(V^2)` |
| DFS | `O(V^2)` |
| BFS | `O(V^2)` |

- **Best, average, and worst traversal time:** `O(V^2)` for both DFS and BFS here, because each visited vertex scans an entire row of `V` possible neighbours. This is specific to the adjacency-matrix representation.
- **Space complexity:** `O(V^2)` for the adjacency matrix, plus `O(V)` for `visited` and the BFS queue.
- DFS recursion can use up to `O(V)` call-stack space.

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

**1. What is a graph?**  
A graph is a collection of vertices connected by edges.

**2. What is the difference between DFS and BFS?**  
DFS explores deeply using recursion or a stack; BFS explores level by level using a queue.

**3. Why is the visited array required?**  
It prevents visiting the same vertex repeatedly and avoids infinite traversal through cycles.

**4. Which data structure is used in BFS?**  
A queue, which follows FIFO order.

**5. What is the traversal complexity with an adjacency matrix?**  
Both DFS and BFS take `O(V^2)` in this implementation.

## 15. Important Exam Points

| Remember | Key point |
| -------- | --------- |
| Graph representation | `graph[i][j] = 1` means an edge exists |
| Undirected edge | Set both `graph[u][v]` and `graph[v][u]` |
| DFS | Mark, print, recursively visit unvisited neighbours |
| BFS | Mark and enqueue; dequeue, print, enqueue unvisited neighbours |
| Visited array | Reset before every traversal |
| BFS queue | `queue[rear++]` inserts; `queue[front++]` removes |
| DFS order | Goes deep before backtracking |
| BFS order | Visits level by level |
