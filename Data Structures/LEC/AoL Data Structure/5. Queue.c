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

struct Queue {
    struct itemData *front;
    struct itemData *rear;
};

struct Queue queue = {NULL, NULL};

void enqueue() {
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

    if (queue.rear != NULL) {
        queue.rear->next = node;
    }
    queue.rear = node;
    if (queue.front == NULL) {
        queue.front = node;
    }
}

void dequeue() {
    if (queue.front == NULL) {
        printf("No data item to delete\n");
        return;
    }

    struct itemData *temp = queue.front;
    queue.front = queue.front->next;

    if (queue.front == NULL) {
        queue.rear = NULL;
    }

    free(temp);
    printf("Data item has been deleted\n");
}

void deleteItemById() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = queue.front;
    struct itemData *prev = NULL;
    int isFound = 0;

    if (curr == NULL) {
        printf("No data item\n");
        return;
    }

    while (curr != NULL) {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    if (isFound == 1) {
        if (prev == NULL) {
            dequeue();
        } else {
            prev->next = curr->next;
            if (curr == queue.rear) {
                queue.rear = prev;
            }
            free(curr);
            printf("Data item has been deleted\n");
        }
    } else {
        printf("Item not found\n");
    }
}

void display() {
    struct itemData *curr = queue.front;
    if (curr == NULL) {
        printf("No data item\n");
        return;
    }

    while (curr != NULL) {
        printf("Id: %d\n", curr->id);
        printf("Weight: %f\n", curr->weight);
        printf("Block: %c\n", curr->block);
        printf("Address: %d\n", curr->address);
        printf("Desc: %s\n", curr->desc);
        curr = curr->next;
    }
}

void search() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = queue.front;
    int isFound = 0;

    if (curr == NULL) {
        printf("No data item\n");
        return;
    }

    while (curr != NULL) {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }

    if (isFound == 0) {
        printf("Data not found\n");
        return;
    }

    printf("Id: %d\n", curr->id);
    printf("Weight: %f\n", curr->weight);
    printf("Block: %c\n", curr->block);
    printf("Address: %d\n", curr->address);
    printf("Desc: %s\n", curr->desc);
}

void update() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData *curr = queue.front;
    int isFound = 0;

    if (curr == NULL) {
        printf("No data item\n");
        return;
    }

    while (curr != NULL) {
        if (curr->id == id) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }

    if (isFound == 1) {
        printf("Enter new data\n");
        printf("Insert ID: ");
        scanf("%d", &curr->id);
        printf("Insert Weight: ");
        scanf("%f", &curr->weight);
        printf("Insert Block: ");
        scanf(" %c", &curr->block);
        printf("Insert Address: ");
        scanf("%d", &curr->address);
        printf("Insert Description: ");
        scanf(" %[^\n]", curr->desc);

        printf("Data has been updated\n");
    } else {
        printf("Data not found\n");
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
                enqueue();
                break;
            case 2:
                update();
                break;
            case 3:
                deleteItemById();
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

    return 0;
}