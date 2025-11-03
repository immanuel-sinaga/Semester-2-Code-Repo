#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct itemData {
    int id;
    float weight;
    char block;
    int address;
    char desc[100];
    struct itemData *left;
    struct itemData *right;
};

struct itemData *root = NULL;

struct itemData* createNode(int id, float weight, char block, int address, char *desc) {
    struct itemData *node = (struct itemData*)malloc(sizeof(struct itemData));
    node->id = id;
    node->weight = weight;
    node->block = block;
    node->address = address;
    strcpy(node->desc, desc);
    node->left = node->right = NULL;
    return node;
}

struct itemData* insert(struct itemData* node, int id, float weight, char block, int address, char *desc) {
    if (node == NULL) return createNode(id, weight, block, address, desc);
    if (id < node->id) node->left = insert(node->left, id, weight, block, address, desc);
    else if (id > node->id) node->right = insert(node->right, id, weight, block, address, desc);
    return node;
}

void insertItem() {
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

    root = insert(root, id, weight, block, address, desc);
}

struct itemData* minValueNode(struct itemData* node) {
    struct itemData* current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

struct itemData* deleteNode(struct itemData* root, int id) {
    if (root == NULL) return root;
    if (id < root->id) root->left = deleteNode(root->left, id);
    else if (id > root->id) root->right = deleteNode(root->right, id);
    else {
        if (root->left == NULL) {
            struct itemData *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            struct itemData *temp = root->left;
            free(root);
            return temp;
        }
        struct itemData* temp = minValueNode(root->right);
        root->id = temp->id;
        root->right = deleteNode(root->right, temp->id);
    }
    return root;
}

void deleteItem() {
    int id;
    printf("Enter the id to delete: ");
    scanf("%d", &id);
    root = deleteNode(root, id);
}

void inorder(struct itemData *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("Id: %d\n", root->id);
        printf("Weight: %f\n", root->weight);
        printf("Block: %c\n", root->block);
        printf("Address: %d\n", root->address);
        printf("Desc: %s\n", root->desc);
        inorder(root->right);
    }
}

void display() {
    if (root == NULL) {
        printf("No data item available\n");
        return;
    }
    inorder(root);
}

struct itemData* searchNode(struct itemData* root, int id) {
    if (root == NULL || root->id == id) return root;
    if (root->id < id) return searchNode(root->right, id);
    return searchNode(root->left, id);
}

void searchItem() {
    int id;
    printf("Enter the id to search: ");
    scanf("%d", &id);
    struct itemData *node = searchNode(root, id);
    if (node != NULL) {
        printf("Id: %d\n", node->id);
        printf("Weight: %f\n", node->weight);
        printf("Block: %c\n", node->block);
        printf("Address: %d\n", node->address);
        printf("Desc: %s\n", node->desc);
    } else {
        printf("Data not found\n");
    }
}

void updateItem() {
    int id;
    printf("Enter the id to update: ");
    scanf("%d", &id);
    struct itemData *node = searchNode(root, id);
    if (node != NULL) {
        printf("Enter new data\n");
        printf("Insert ID: ");
        scanf("%d", &node->id);
        printf("Insert Weight: ");
        scanf("%f", &node->weight);
        printf("Insert Block: ");
        scanf(" %c", &node->block);
        printf("Insert Address: ");
        scanf("%d", &node->address);
        printf("Insert Description: ");
        scanf(" %[^\n]", node->desc);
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
                insertItem();
                break;
            case 2:
                updateItem();
                break;
            case 3:
                deleteItem();
                break;
            case 4:
                searchItem();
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