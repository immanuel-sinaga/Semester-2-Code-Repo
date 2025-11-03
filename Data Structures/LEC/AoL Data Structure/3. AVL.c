#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct itemData {
    int id;
    float weight;
    char block;
    int address;
    char desc[100];
    int height;
    struct itemData *left;
    struct itemData *right;
};

struct itemData *root = NULL;

int max(int a, int b) {
    return (a > b) ? a : b;
}

int height(struct itemData *N) {
    if (N == NULL)
        return 0;
    return N->height;
}

struct itemData* newNode(int id, float weight, char block, int address, char desc[]) {
    struct itemData* node = (struct itemData*)malloc(sizeof(struct itemData));
    node->id = id;
    node->weight = weight;
    node->block = block;
    node->address = address;
    strcpy(node->desc, desc);
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

struct itemData *rightRotate(struct itemData *y) {
    struct itemData *x = y->left;
    struct itemData *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

struct itemData *leftRotate(struct itemData *x) {
    struct itemData *y = x->right;
    struct itemData *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int getBalance(struct itemData *N) {
    if (N == NULL)
        return 0;
    return height(N->left) - height(N->right);
}

struct itemData* insertNode(struct itemData* node, int id, float weight, char block, int address, char desc[]) {
    if (node == NULL)
        return newNode(id, weight, block, address, desc);

    if (id < node->id)
        node->left = insertNode(node->left, id, weight, block, address, desc);
    else if (id > node->id)
        node->right = insertNode(node->right, id, weight, block, address, desc);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && id < node->left->id)
        return rightRotate(node);

    if (balance < -1 && id > node->right->id)
        return leftRotate(node);

    if (balance > 1 && id > node->left->id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && id < node->right->id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

struct itemData *minValueNode(struct itemData* node) {
    struct itemData* current = node;

    while (current->left != NULL)
        current = current->left;

    return current;
}

struct itemData* deleteNode(struct itemData* root, int id) {
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = deleteNode(root->left, id);
    else if (id > root->id)
        root->right = deleteNode(root->right, id);
    else {
        if ((root->left == NULL) || (root->right == NULL)) {
            struct itemData *temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else
                *root = *temp;
            free(temp);
        } else {
            struct itemData* temp = minValueNode(root->right);
            root->id = temp->id;
            root->right = deleteNode(root->right, temp->id);
        }
    }

    if (root == NULL)
        return root;

    root->height = max(height(root->left), height(root->right)) + 1;

    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void preOrder(struct itemData *root) {
    if (root != NULL) {
        printf("Id: %d\n", root->id);
        printf("Weight: %f\n", root->weight);
        printf("Block: %c\n", root->block);
        printf("Address: %d\n", root->address);
        printf("Description: %s\n\n", root->desc);
        preOrder(root->left);
        preOrder(root->right);
    }
}

struct itemData* searchNode(struct itemData* root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (root->id < id)
        return searchNode(root->right, id);

    return searchNode(root->left, id);
}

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

    root = insertNode(root, id, weight, block, address, desc);
}

void deleteItem() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);
    root = deleteNode(root, id);
}

void search() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData* result = searchNode(root, id);
    if (result != NULL) {
        printf("Id: %d\n", result->id);
        printf("Weight: %f\n", result->weight);
        printf("Block: %c\n", result->block);
        printf("Address: %d\n", result->address);
        printf("Description: %s\n", result->desc);
    } else {
        printf("Data not found\n");
    }
}

void update() {
    int id;
    printf("Enter the id: ");
    scanf("%d", &id);

    struct itemData* result = searchNode(root, id);
    if (result != NULL) {
        printf("Enter new data\n");
        printf("Insert ID: ");
        scanf("%d", &result->id);
        printf("Insert Weight: ");
        scanf("%f", &result->weight);
        printf("Insert Block: ");
        scanf(" %c", &result->block);
        printf("Insert Address: ");
        scanf("%d", &result->address);
        printf("Insert Description: ");
        scanf(" %[^\n]", result->desc);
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
                insert();
                break;
            case 2:
                update();
                break;
            case 3:
                deleteItem();
                break;
            case 4:
                search();
                break;
            case 5:
                preOrder(root);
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