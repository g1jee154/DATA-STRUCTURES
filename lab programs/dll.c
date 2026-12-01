
#include <stdio.h>
#include <stdlib.h>

// Structure of a doubly linked list node
struct node {
    int data;
    struct node *prev, *next;
};

struct node *head = NULL;

// Create a new node
struct node* createNode(int value) {
    struct node *newnode;

    newnode = (struct node*)malloc(sizeof(struct node));

    newnode->data = value;
    newnode->prev = NULL;
    newnode->next = NULL;

    return newnode;
}

// Insert a node at the end
void createList(int value) {
    struct node *newnode, *temp;

    newnode = createNode(value);

    if (head == NULL) {
        head = newnode;
        return;
    }

    temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newnode;
    newnode->prev = temp;
}

// Insert a node to the left of a given node
void insertLeft(int key, int value) {
    struct node *temp, *newnode;

    temp = head;

    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node not found!\n");
        return;
    }

    newnode = createNode(value);

    newnode->next = temp;
    newnode->prev = temp->prev;

    if (temp->prev != NULL) {
        temp->prev->next = newnode;
    } else {
        head = newnode;
    }

    temp->prev = newnode;

    printf("Node inserted successfully.\n");
}

// Delete a node based on a specific value
void deleteNode(int value) {
    struct node *temp = head;

    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node not found!\n");
        return;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    } else {
        head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    free(temp);

    printf("Node deleted successfully.\n");
}

// Display the list
void display() {
    struct node *temp = head;

    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("Doubly Linked List: ");

    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Main function
int main() {
    int choice, value, key, n, i;

    while (1) {
        printf("\n--- DOUBLY LINKED LIST ---\n");
        printf("1. Create List\n");
        printf("2. Insert to the Left of a Node\n");
        printf("3. Delete a Node by Value\n");
        printf("4. Display List\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &n);

                for (i = 0; i < n; i++) {
                    printf("Enter data: ");
                    scanf("%d", &value);
                    createList(value);
                }
                break;

            case 2:
                printf("Enter the node value: ");
                scanf("%d", &key);

                printf("Enter value to insert: ");
                scanf("%d", &value);

                insertLeft(key, value);
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &value);

                deleteNode(value);
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

