#include <stdio.h>
#include <stdlib.h>

/* A node stores one integer and the address of the next node. */
struct Node {
    int data;
    struct Node *next;
};

/* Insert a new value so that the list remains in ascending order. */
struct Node *insertByOrder(struct Node *head, int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *current;

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return head;
    }

    newNode->data = value;
    newNode->next = NULL;

    /* Insert at the beginning when the list is empty or value is smallest. */
    if (head == NULL || value < head->data) {
        newNode->next = head;
        head = newNode;
        return head;
    }

    /* Find the correct position for the new node. */
    current = head;
    while (current->next != NULL && current->next->data <= value) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;

    return head;
}

/* Delete the node at a 1-based position. */
struct Node *deleteByPosition(struct Node *head, int position) {
    struct Node *current;
    struct Node *temp;
    int i;

    if (head == NULL || position <= 0) {
        printf("Invalid position or list is empty.\n");
        return head;
    }

    /* Delete the first node. */
    if (position == 1) {
        temp = head;
        head = head->next;
        printf("Deleted %d from position 1.\n", temp->data);
        free(temp);
        return head;
    }

    current = head;
    for (i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }

    if (current == NULL || current->next == NULL) {
        printf("Position does not exist.\n");
        return head;
    }

    temp = current->next;
    current->next = temp->next;
    printf("Deleted %d from position %d.\n", temp->data, position);
    free(temp);

    return head;
}

/* Search for the first node containing the key. */
void searchByKey(struct Node *head, int key) {
    int position = 1;

    while (head != NULL) {
        if (head->data == key) {
            printf("%d found at position %d.\n", key, position);
            return;
        }
        head = head->next;
        position++;
    }

    printf("%d not found in the list.\n", key);
}

/* Delete the first node containing the key. */
struct Node *deleteByKey(struct Node *head, int key) {
    struct Node *current;
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return head;
    }

    /* The key may be in the first node. */
    if (head->data == key) {
        temp = head;
        head = head->next;
        free(temp);
        printf("%d deleted from the list.\n", key);
        return head;
    }

    current = head;
    while (current->next != NULL && current->next->data != key) {
        current = current->next;
    }

    if (current->next == NULL) {
        printf("%d not found. Nothing deleted.\n", key);
        return head;
    }

    temp = current->next;
    current->next = temp->next;
    free(temp);
    printf("%d deleted from the list.\n", key);

    return head;
}

/* Display all nodes from the first node to NULL. */
void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (head != NULL) {
        printf("%d", head->data);
        if (head->next != NULL) {
            printf(" -> ");
        }
        head = head->next;
    }
    printf(" -> NULL\n");
}

/* Release all dynamically allocated nodes before the program ends. */
void freeList(struct Node *head) {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void) {
    struct Node *head = NULL;
    int choice, value, position, key;

    do {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Insert by order\n");
        printf("2. Delete by position\n");
        printf("3. Search by key\n");
        printf("4. Delete by key\n");
        printf("5. Display list\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                head = insertByOrder(head, value);
                display(head);
                break;

            case 2:
                printf("Enter position to delete (starting from 1): ");
                if (scanf("%d", &position) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                head = deleteByPosition(head, position);
                display(head);
                break;

            case 3:
                printf("Enter key to search: ");
                if (scanf("%d", &key) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                searchByKey(head, key);
                display(head);
                break;

            case 4:
                printf("Enter key to delete: ");
                if (scanf("%d", &key) != 1) {
                    printf("Invalid input. Exiting.\n");
                    freeList(head);
                    return 0;
                }
                head = deleteByKey(head, key);
                display(head);
                break;

            case 5:
                display(head);
                break;

            case 0:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    freeList(head);
    return 0;
}
