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

    if (head == NULL) {
        head = node;
        tail = node;
        node->next = node;
    } else {
        node->next = head;
        tail->next = node;
        head = node;
    }
}

void deleteAtHead() {
    if (head == NULL) {
        printf("No items to delete\n");
        return;
    }
    if (head == tail) {
        free(head);
        head = NULL;
        tail = NULL;
    } else {
        struct itemData *temp = head;
        tail->next = head->next;
        head = head->next;
        free(temp);
    }
    printf("Head item deleted\n");
}

void deleteAtTail() {
    if (tail == NULL) {
        printf("No items to delete\n");
        return;
    }
    if (head == tail) {
        free(tail);
        head = NULL;
        tail = NULL;
    } else {
        struct itemData *curr = head;
        while (curr->next != tail) {
            curr = curr->next;
        }
        curr->next = head;
        free(tail);
        tail = curr;
    }
    printf("Tail item deleted\n");
}

void deleteAtMiddle() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = head;
    struct itemData *prev = NULL;
    int isFound = 0;

    if (curr == NULL) {
        printf("No items to delete\n");
        return;
    }

    do {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != head);

    if (isFound) {
        if (curr == head) {
            deleteAtHead();
        } else if (curr == tail) {
            deleteAtTail();
        } else {
            prev->next = curr->next;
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
    int i = 1;

    do {
        printf("Id: %d\n", curr->id);
        printf("Weight: %f\n", curr->weight);
        printf("Block: %c\n", curr->block);
        printf("Address: %d\n", curr->address);
        printf("Description: %s\n", curr->desc);
        curr = curr->next;
        i++;
    } while (curr != head);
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

    do {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    } while (curr != head);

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

    do {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    } while (curr != head);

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