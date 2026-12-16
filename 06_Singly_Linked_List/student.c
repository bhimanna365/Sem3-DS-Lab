#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

/* Insert a new node at the beginning of the list. */
void insertFront(struct Node **head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = *head;
    *head = newNode;

    printf("%d inserted at the front.\n", value);
}

/* Insert a new node at the end of the list. */
void insertRear(struct Node **head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *current;

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    printf("%d inserted at the rear.\n", value);
}

/* Delete the first node that contains the given key. */
void deleteByKey(struct Node **head, int key) {
    struct Node *current = *head;
    struct Node *previous = NULL;

    while (current != NULL && current->data != key) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Key %d not found.\n", key);
        return;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    printf("Node with key %d deleted.\n", key);
    free(current);
}

/* Search for and display the item at a 1-based position. */
void searchByPosition(struct Node *head, int position) {
    struct Node *current = head;
    int i = 1;

    if (position <= 0) {
        printf("Invalid position.\n");
        return;
    }

    while (current != NULL && i < position) {
        current = current->next;
        i++;
    }

    if (current == NULL) {
        printf("Position not found.\n");
    } else {
        printf("Item at position %d is %d.\n", position, current->data);
    }
}

/* Display all nodes from the head up to NULL. */
void display(struct Node *head) {
    struct Node *current = head;

    if (current == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (current != NULL) {
        printf("%d", current->data);
        current = current->next;
        if (current != NULL) {
            printf(" -> ");
        }
    }
    printf(" -> NULL\n");
}

/* Free all nodes before the program terminates. */
void freeList(struct Node *head) {
    struct Node *current = head;

    while (current != NULL) {
        struct Node *temp = current;
        current = current->next;
        free(temp);
    }
}

int main(void) {
    struct Node *head = NULL;
    int choice, value, position;

    while (1) {
        printf("\n--- Singly Linked List ---\n");
        printf("1. Insert front\n");
        printf("2. Insert rear\n");
        printf("3. Delete a node by key\n");
        printf("4. Search by position\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                insertFront(&head, value);
                display(head);
                break;

            case 2:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                insertRear(&head, value);
                display(head);
                break;

            case 3:
                printf("Enter key to delete: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                deleteByKey(&head, value);
                display(head);
                break;

            case 4:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                searchByPosition(head, position);
                display(head);
                break;

            case 5:
                display(head);
                break;

            case 6:
                freeList(head);
                printf("Memory released. Program ended.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
                display(head);
        }
    }

    freeList(head);
    return 0;
}
