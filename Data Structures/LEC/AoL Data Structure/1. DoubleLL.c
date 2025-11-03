#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct itemData {
    int id;
    float weight;
    char block;
    int address;
    char desc[100];
    struct itemData *next;
    struct itemData *prev;
};

struct itemData *head = NULL;
struct itemData *tail = NULL;

void insert() {
    int id;
    float weight;
    char block;
    int address;
    char desc[100];

    printf("Insert ID: ");
    scanf("%d", &id);
    printf("Insert Weight: ");
    scanf("%f", &weight);
    printf("Insert Block: ");
    scanf(" %c", &block);
    printf("Insert Address: ");
    scanf("%d", &address);
    printf("Insert Description: ");
    scanf(" %[^\n]", desc);

    struct itemData *node = (struct itemData*)malloc(sizeof(struct itemData));
    node->id = id;
    node->weight = weight;
    node->block = block;
    node->address = address;
    strcpy(node->desc, desc);
    node->next = NULL;
    node->prev = tail;

    if (tail != NULL) {
        tail->next = node;
    }
    tail = node;

    if (head == NULL) {
        head = node;
    }
}

void deleteAtHead() {
    if (head == NULL) {
        printf("No items to delete\n");
        return;
    }

    struct itemData *temp = head;
    head = head->next;

    if (head != NULL) {
        head->prev = NULL;
    } else {
        tail = NULL;
    }

    free(temp);
    printf("Head item deleted\n");
}

void deleteAtTail() {
    if (tail == NULL) {
        printf("No items to delete\n");
        return;
    }

    struct itemData *temp = tail;
    tail = tail->prev;

    if (tail != NULL) {
        tail->next = NULL;
    } else {
        head = NULL;
    }

    free(temp);
    printf("Tail item deleted\n");
}

void deleteAtMiddle() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = head;
    int isFound = 0;

    if (curr == NULL) {
        printf("No items to delete\n");
        return;
    }

    while (curr != NULL) {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }

    if (isFound) {
        if (curr == head) {
            deleteAtHead();
        } else if (curr == tail) {
            deleteAtTail();
        } else {
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
            free(curr);
            printf("Middle item deleted\n");
        }
    } else {
        printf("Item not found\n");
    }
}

void display() {
    if (head == NULL) {
        printf("No items to display\n");
        return;
    }

    struct itemData *curr = head;

    while (curr != NULL) {
        printf("Id: %d\n", curr->id);
        printf("Weight: %f\n", curr->weight);
        printf("Block: %c\n", curr->block);
        printf("Address: %d\n", curr->address);
        printf("Description: %s\n", curr->desc);
        curr = curr->next;
    }
}

void search() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = head;
    int isFound = 0;

    if (curr == NULL) {
        printf("No items to search\n");
        return;
    }

    while (curr != NULL) {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }

    if (isFound) {
        printf("Id: %d\n", curr->id);
        printf("Weight: %f\n", curr->weight);
        printf("Block: %c\n", curr->block);
        printf("Address: %d\n", curr->address);
        printf("Description: %s\n", curr->desc);
    } else {
        printf("Item not found\n");
    }
}

void update() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = head;
    int isFound = 0;

    if (curr == NULL) {
        printf("No items to update\n");
        return;
    }

    while (curr != NULL) {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }

    if (isFound) {
        int newId;
        float weight;
        char block;
        int address;
        char desc[100];

        printf("Enter new data\n");
        printf("Insert ID: ");
        scanf("%d", &newId);
        printf("Insert Weight: ");
        scanf("%f", &weight);
        printf("Insert Block: ");
        scanf(" %c", &block);
        printf("Insert Address: ");
        scanf("%d", &address);
        printf("Insert Description: ");
        scanf(" %[^\n]", desc);

        curr->id = newId;
        curr->weight = weight;
        curr->block = block;
        curr->address = address;
        strcpy(curr->desc, desc);

        printf("Data has been updated\n");
    } else {
        printf("Item not found\n");
    }
}

int main() {
    int inputSelection;

    do {
        printf("\n");
        printf("Warehouse Management Software\n");
        printf("1. Create Item\n");
        printf("2. Update Item\n");
        printf("3. Delete Item\n");
        printf("4. Search Item\n");
        printf("5. Display All Items\n");
        printf("6. Quit\n");
        printf("Select: ");
        
        scanf("%d", &inputSelection);
        
        switch (inputSelection) {
            case 1:
                insert();
                break;
            case 2:
                update();
                break;
            case 3:
                deleteAtMiddle();
                break;
            case 4:
                search();
                break;
            case 5:
                display();
                break;
            case 6:
                break;
            default:
                printf("Invalid Input\n");
                break;
        }
    } while (inputSelection != 6);
}