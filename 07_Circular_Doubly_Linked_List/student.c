#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

/* Create a header node for the circular doubly linked list. */
struct Node *createHeader(void) {
    struct Node *head = (struct Node *)malloc(sizeof(struct Node));

    if (head == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    head->next = head;
    head->prev = head;
    return head;
}

/* Insert a new node at the front of the list. */
void insertFront(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->next = head->next;
    newNode->prev = head;
    head->next->prev = newNode;
    head->next = newNode;

    printf("%d inserted at the front.\n", value);
}

/* Insert a new node at the rear of the list. */
void insertRear(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    newNode->prev = head->prev;
    newNode->next = head;
    head->prev->next = newNode;
    head->prev = newNode;

    printf("%d inserted at the rear.\n", value);
}

/* Delete the data node at the given 1-based position. */
void deleteByPosition(struct Node *head, int position) {
    struct Node *current = head->next;
    int i;

    if (position <= 0 || current == head) {
        printf("Invalid position or list is empty.\n");
        return;
    }

    for (i = 1; i < position && current != head; i++) {
        current = current->next;
    }

    if (current == head) {
        printf("Position not found.\n");
        return;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;

    printf("%d deleted from position %d.\n", current->data, position);
    free(current);
}

/* Search for the first node containing the given key. */
void searchByKey(struct Node *head, int key) {
    struct Node *current = head->next;
    int position = 1;

    while (current != head && current->data != key) {
        current = current->next;
        position++;
    }

    if (current == head) {
        printf("Key %d not found.\n", key);
    } else {
        printf("Key %d found at position %d.\n", key, position);
    }
}

/* Display the data nodes in forward order. */
void display(struct Node *head) {
    struct Node *current = head->next;

    if (current == head) {
        printf("List is empty.\n");
        return;
    }

    printf("List: HEAD <-> ");
    while (current != head) {
        printf("%d", current->data);
        current = current->next;
        if (current != head) {
            printf(" <-> ");
        }
    }
    printf(" <-> HEAD\n");
}

/* Free all data nodes and then the header node. */
void freeList(struct Node *head) {
    struct Node *current = head->next;

    while (current != head) {
        struct Node *temp = current;
        current = current->next;
        free(temp);
    }

    free(head);
}

int main(void) {
    struct Node *head = createHeader();
    int choice, value, position;

    while (1) {
        printf("\n--- Circular Doubly Linked List with Header ---\n");
        printf("1. Insert front\n");
        printf("2. Insert rear\n");
        printf("3. Delete by position\n");
        printf("4. Search by key\n");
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
                insertFront(head, value);
                display(head);
                break;

            case 2:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                insertRear(head, value);
                display(head);
                break;

            case 3:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                deleteByPosition(head, position);
                display(head);
                break;

            case 4:
                printf("Enter key to search: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                searchByKey(head, value);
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
