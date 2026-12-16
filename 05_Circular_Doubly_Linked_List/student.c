#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

/* Create the header node. An empty list points back to the header. */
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

/* Insert a new node so that the list remains in ascending order. */
void insertByOrder(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *current;

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = value;
    current = head->next;

    /* Stop at the first node whose value is greater than value. */
    while (current != head && current->data <= value) {
        current = current->next;
    }

    /* Insert newNode just before current. */
    newNode->next = current;
    newNode->prev = current->prev;
    current->prev->next = newNode;
    current->prev = newNode;

    printf("%d inserted in ascending order.\n", value);
}

/* Delete the data node at a 1-based position. */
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

/* Delete the first node containing the given key. */
void deleteByKey(struct Node *head, int key) {
    struct Node *current = head->next;

    while (current != head && current->data != key) {
        current = current->next;
    }

    if (current == head) {
        printf("Key %d not found.\n", key);
        return;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;
    printf("First occurrence of key %d deleted.\n", key);
    free(current);
}

/* Display the value stored at a 1-based position. */
void searchByPosition(struct Node *head, int position) {
    struct Node *current = head->next;
    int i;

    if (position <= 0) {
        printf("Invalid position.\n");
        return;
    }

    for (i = 1; i < position && current != head; i++) {
        current = current->next;
    }

    if (current == head) {
        printf("Position not found.\n");
    } else {
        printf("Element at position %d is %d.\n", position, current->data);
    }
}

/* Print all data nodes, moving forward from the header. */
void display(struct Node *head) {
    struct Node *current = head->next;

    if (current == head) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (current != head) {
        printf("%d", current->data);
        current = current->next;
        if (current != head) {
            printf(" <-> ");
        }
    }
    printf(" <-> HEAD\n");
}

/* Release every data node and finally the header node. */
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
        printf("\n--- Circular Doubly Linked List ---\n");
        printf("1. Insert by order\n");
        printf("2. Delete by position\n");
        printf("3. Delete by key\n");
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
                insertByOrder(head, value);
                display(head);
                break;

            case 2:
                printf("Enter position: ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                deleteByPosition(head, position);
                display(head);
                break;

            case 3:
                printf("Enter key: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                deleteByKey(head, value);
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
