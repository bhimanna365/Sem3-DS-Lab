#include <stdio.h>
#include <stdlib.h>

/* Displays all elements of the array. */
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

/* Sorts the array in ascending order using bubble sort. */
void sortAscending(int *a, int n)
{
    int i, j, temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

/* Inserts a value at its correct position in ascending order. */
void insertByOrder(int **a, int *n, int *capacity)
{
    int value, i;
    int *temp;

    printf("Enter value to insert: ");
    if (scanf("%d", &value) != 1)
        return;

    /* Reverse may have changed the order, so restore ascending order first. */
    sortAscending(*a, *n);

    if (*n == *capacity)
    {
        *capacity = (*capacity == 0) ? 1 : (*capacity * 2);
        temp = (int *)realloc(*a, (*capacity) * sizeof(int));

        if (temp == NULL)
        {
            printf("Memory allocation failed.\n");
            return;
        }

        *a = temp;
    }

    i = *n - 1;

    /* Shift larger elements one position to the right. */
    while (i >= 0 && (*a)[i] > value)
    {
        (*a)[i + 1] = (*a)[i];
        i--;
    }

    (*a)[i + 1] = value;
    (*n)++;

    printf("%d inserted in ascending order.\n", value);
}

/* Deletes an element from a given 1-based position. */
void deleteByPosition(int *a, int *n)
{
    int position, i;

    if (*n == 0)
    {
        printf("Array is empty. Nothing to delete.\n");
        return;
    }

    printf("Enter position to delete (1 to %d): ", *n);
    if (scanf("%d", &position) != 1)
        return;

    if (position < 1 || position > *n)
    {
        printf("Invalid position.\n");
        return;
    }

    /* Shift elements after the selected position to the left. */
    for (i = position - 1; i < *n - 1; i++)
        a[i] = a[i + 1];

    (*n)--;
    printf("Element at position %d deleted.\n", position);
}

/* Searches for the first occurrence of a key. */
void searchByKey(int *a, int n)
{
    int key, i, found = 0;

    printf("Enter key to search: ");
    if (scanf("%d", &key) != 1)
        return;

    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
        {
            printf("%d found at position %d.\n", key, i + 1);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("%d not found in the array.\n", key);
}

/* Reverses the array by swapping elements from both ends. */
void reverseArray(int *a, int n)
{
    int left = 0, right = n - 1, temp;

    while (left < right)
    {
        temp = a[left];
        a[left] = a[right];
        a[right] = temp;

        left++;
        right--;
    }

    printf("Array reversed.\n");
}

int main(void)
{
    int *a, n, capacity, i, choice;

    printf("Enter initial number of elements: ");
    if (scanf("%d", &n) != 1 || n < 0)
    {
        printf("Invalid size.\n");
        return 1;
    }

    capacity = (n > 0) ? n : 1;
    a = (int *)malloc(capacity * sizeof(int));

    if (a == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    if (n > 0)
    {
        printf("Enter %d elements: ", n);
        for (i = 0; i < n; i++)
        {
            if (scanf("%d", &a[i]) != 1)
            {
                printf("Invalid input.\n");
                free(a);
                return 1;
            }
        }
    }

    do
    {
        printf("\n----- ARRAY OPERATIONS -----\n");
        printf("1. Insert by order\n");
        printf("2. Delete by position\n");
        printf("3. Search by key\n");
        printf("4. Reverse the contents\n");
        printf("5. Display array\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice)
        {
            case 1:
                insertByOrder(&a, &n, &capacity);
                display(a, n);
                break;

            case 2:
                deleteByPosition(a, &n);
                display(a, n);
                break;

            case 3:
                searchByKey(a, n);
                display(a, n);
                break;

            case 4:
                reverseArray(a, n);
                display(a, n);
                break;

            case 5:
                display(a, n);
                break;

            case 0:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    free(a);
    return 0;
}
