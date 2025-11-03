#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_HEAP_SIZE 100

struct itemData {
    int id;
    float weight;
    char block;
    int address;
    char desc[100];
};

struct itemData heap[MAX_HEAP_SIZE];
int heapSize = 0;

void swap(struct itemData *a, struct itemData *b) {
    struct itemData temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].id > heap[parent].id) {
            swap(&heap[index], &heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void heapifyDown(int index) {
    while (2 * index + 1 < heapSize) {
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;
        int largest = index;
        if (heap[leftChild].id > heap[largest].id) {
            largest = leftChild;
        }
        if (rightChild < heapSize && heap[rightChild].id > heap[largest].id) {
            largest = rightChild;
        }
        if (largest != index) {
            swap(&heap[index], &heap[largest]);
            index = largest;
        } else {
            break;
        }
    }
}

void insert() {
    if (heapSize == MAX_HEAP_SIZE) {
        printf("Heap is full\n");
        return;
    }

    struct itemData item;
    printf("Insert ID: ");
    scanf("%d", &item.id);
    printf("Insert Weight: ");
    scanf("%f", &item.weight);
    printf("Insert Block: ");
    scanf(" %c", &item.block);
    printf("Insert Address: ");
    scanf("%d", &item.address);
    printf("Insert Description: ");
    scanf(" %[^\n]", item.desc);

    heap[heapSize] = item;
    heapifyUp(heapSize);
    heapSize++;
}

void deleteAtHead() {
    if (heapSize == 0) {
        printf("Heap is empty\n");
        return;
    }

    printf("Deleted item ID: %d\n", heap[0].id);
    heap[0] = heap[heapSize - 1];
    heapSize--;
    heapifyDown(0);
}

void display() {
    if (heapSize == 0) {
        printf("No items in heap\n");
        return;
    }

    for (int i = 0; i < heapSize; i++) {
        printf("Id: %d\n", heap[i].id);
        printf("Weight: %f\n", heap[i].weight);
        printf("Block: %c\n", heap[i].block);
        printf("Address: %d\n", heap[i].address);
        printf("Desc: %s\n", heap[i].desc);
    }
}

void search() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    for (int i = 0; i < heapSize; i++) {
        if (heap[i].id == id) {
            printf("Id: %d\n", heap[i].id);
            printf("Weight: %f\n", heap[i].weight);
            printf("Block: %c\n", heap[i].block);
            printf("Address: %d\n", heap[i].address);
            printf("Desc: %s\n", heap[i].desc);
            return;
        }
    }
    printf("Item not found\n");
}

void update() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    for (int i = 0; i < heapSize; i++) {
        if (heap[i].id == id) {
            struct itemData item;
            printf("Enter new data\n");
            printf("Insert ID: ");
            scanf("%d", &item.id);
            printf("Insert Weight: ");
            scanf("%f", &item.weight);
            printf("Insert Block: ");
            scanf(" %c", &item.block);
            printf("Insert Address: ");
            scanf("%d", &item.address);
            printf("Insert Description: ");
            scanf(" %[^\n]", item.desc);

            heap[i] = item;
            heapifyUp(i);
            heapifyDown(i);

            printf("Data has been updated\n");
            return;
        }
    }
    printf("Item not found\n");
}

void deleteAtMiddle() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    for (int i = 0; i < heapSize; i++) {
        if (heap[i].id == id) {
            heap[i] = heap[heapSize - 1];
            heapSize--;
            heapifyDown(i);
            printf("Item deleted\n");
            return;
        }
    }
    printf("Item not found\n");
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

    return 0;
}