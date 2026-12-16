#include <stdio.h>
#include <stdlib.h>

void display(int *a, int n)
{
    int i;

    if (n == 0)
    {
        printf("Array is empty.\n");
        return;
    }

    printf("Array: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void insert(int **a, int *n, int *capacity)
{
    int pos, value, i;
    int *temp;

    printf("Enter position to insert (1 to %d): ", *n + 1);
    scanf("%d", &pos);

    if (pos < 1 || pos > *n + 1)
    {
        printf("Invalid position!\n");
        return;
    }

    if (*n == *capacity)
    {
        int new_capacity = (*capacity == 0) ? 1 : *capacity * 2;
        temp = realloc(*a, new_capacity * sizeof(int));

        if (temp == NULL)
        {
            printf("Memory allocation failed!\n");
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
        printf("%d deleted successfully.\n", key);
    }
    else
        printf("Key not found!\n");
}

void searchByPosition(int *a, int n)
{
    int pos;

    printf("Enter position to search (1 to %d): ", n);
    scanf("%d", &pos);

    if (pos >= 1 && pos <= n)
        printf("Element at position %d is %d.\n", pos, a[pos - 1]);
    else
        printf("Invalid position!\n");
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
        printf("Invalid array size!\n");
        return 1;
    }

    capacity = (n == 0) ? 1 : n;
    a = malloc(capacity * sizeof(int));

    if (a == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("Enter %d array elements: ", n);
    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    display(a, n);

    do
    {
        printf("\n----- ARRAY MENU -----");
        printf("\n1. Insert by Position");
        printf("\n2. Delete by Key");
        printf("\n3. Search by Position");
        printf("\n4. Reverse the Array");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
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
                printf("Array reversed successfully.\n");
                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

        if (choice >= 1 && choice <= 4)
            display(a, n);

    } while (choice != 5);

    free(a);
    return 0;
}
