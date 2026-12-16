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
