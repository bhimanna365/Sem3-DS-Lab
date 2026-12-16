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
