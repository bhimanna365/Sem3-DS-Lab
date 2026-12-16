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
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void insertByPosition(int value, int pos)
{
    struct Node *newNode, *temp;
    int i;

    if (pos < 1)
    {
        printf("Invalid position.\n");
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (pos == 1)
    {
        newNode->next = head;
        head = newNode;
        printf("%d inserted at position %d.\n", value, pos);
        return;
    }

    temp = head;
    for (i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Invalid position.\n");
        free(newNode);
        return;
    }

    newNode->next = temp->next;
    temp->next = newNode;
    printf("%d inserted at position %d.\n", value, pos);
}

void deleteFront()
{
    struct Node *temp;

    if (head == NULL)
    {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    temp = head;
    head = head->next;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void deleteRear()
{
    struct Node *temp, *prev;

    if (head == NULL)
    {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    if (head->next == NULL)
    {
        printf("Deleted element: %d\n", head->data);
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

    printf("Deleted element: %d\n", temp->data);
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
            printf("%d found at position %d.\n", key, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }

    printf("%d not found in the list.\n", key);
}

int main()
{
    int choice, value, pos;

    do
    {
        printf("\n--- Singly Linked List ---\n");
        printf("1. Insert by position\n");
        printf("2. Delete rear\n");
        printf("3. Delete front\n");
        printf("4. Search by value\n");
        printf("5. Exit\n");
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
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}
