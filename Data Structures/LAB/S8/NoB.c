#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct BinaryTreeNode {
    char ID[10];
    char berat[10];
    char kotaAsal[10];
    char kotaTujuan[10];
    int key;
    struct BinaryTreeNode *left, *right;
};

struct BinaryTreeNode* newNodeCreate(char ID[], char berat[], char kotaAsal[], char kotaTujuan[]) {
    struct BinaryTreeNode* temp = (struct BinaryTreeNode*)malloc(sizeof(struct BinaryTreeNode));
    strcpy(temp->ID, ID);
    strcpy(temp->berat, berat);
    strcpy(temp->kotaAsal, kotaAsal);
    strcpy(temp->kotaTujuan, kotaTujuan);
    temp->left = NULL;
    temp->right = NULL;
    temp->key = atoi(ID); // Keep the key for insertion ordering
    return temp;
}

struct BinaryTreeNode* insertNode(struct BinaryTreeNode* node, char ID[], char berat[], char kotaAsal[], char kotaTujuan[]) {
    if (node == NULL) {
        return newNodeCreate(ID, berat, kotaAsal, kotaTujuan);
    }
    if (atoi(ID) < node->key) {
        node->left = insertNode(node->left, ID, berat, kotaAsal, kotaTujuan);
    } else if (atoi(ID) > node->key) {
        node->right = insertNode(node->right, ID, berat, kotaAsal, kotaTujuan);
    }
    return node;
}

// In-order traversal
void inOrder(struct BinaryTreeNode* root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("%s, %s, %s, %s\n", root->ID, root->berat, root->kotaAsal, root->kotaTujuan);
        inOrder(root->right);
    }
}

// Search function
struct BinaryTreeNode* searchNode(struct BinaryTreeNode* root, char ID[]) {
    if (root == NULL || strcmp(root->ID, ID) == 0) {
        return root;
    }
    //Jika ID lebih kecil dari ID node saat ini, kita melanjutkan pencarian di subpohon kiri
    if (strcmp(ID, root->ID) < 0) {
        return searchNode(root->left, ID);
    }
    return searchNode(root->right, ID);
}

// Find the node with the minimum key value
struct BinaryTreeNode* minValueNode(struct BinaryTreeNode* node) {
    struct BinaryTreeNode* current = node;
    //Selama node saat ini ada dan memiliki anak kiri, pindah ke anak kiri
//Loop akan berlanjut hingga mencapai node paling kiri, yang merupakan node dengan ID terkecil dalam BST.
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

// Delete function
struct BinaryTreeNode* deleteNode(struct BinaryTreeNode* root, char ID[]) {
    if (root == NULL) {
        return root;
    }

//Jika ID lebih kecil dari ID node saat ini, lanjutkan ke subpohon kiri.
    if (strcmp(ID, root->ID) < 0) {
        root->left = deleteNode(root->left, ID);
    } else if (strcmp(ID, root->ID) > 0) {
        //Jika node tidak memiliki anak kiri (root->left == NULL), gantikan dengan anak kanan.
        root->right = deleteNode(root->right, ID);
    } else {
        if (root->left == NULL) {
            struct BinaryTreeNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct BinaryTreeNode* temp = root->left;
            free(root);
            return temp;
        }

        struct BinaryTreeNode* temp = minValueNode(root->right);
        strcpy(root->ID, temp->ID);
        strcpy(root->berat, temp->berat);
        strcpy(root->kotaAsal, temp->kotaAsal);
        strcpy(root->kotaTujuan, temp->kotaTujuan);
        root->key = temp->key;

        root->right = deleteNode(root->right, temp->ID);
    }
    return root;
}

int main() {
    struct BinaryTreeNode* root = NULL;
    int choice;
    char searchID[10];

    // Inserting nodes
    root = insertNode(root, "002", "7.1", "Jambi", "Cirebon");
    insertNode(root, "005", "5.2", "Sumedang", "Bandung");
    insertNode(root, "007", "7.7", "Malang", "Cimahi");
    insertNode(root, "001", "8.1", "Solo", "Bogor");
    insertNode(root, "009", "0.1", "Bekasi", "Depok");
    insertNode(root, "008", "10.0", "Garut", "Banjar");
    insertNode(root, "004", "3.3", "Cimahi", "Sumedang");
    insertNode(root, "003", "4.7", "Subang", "Solo");
    insertNode(root, "010", "9.9", "Tasik", "Jambi");
    insertNode(root, "006", "1.0", "Aceh", "Ambon");

    while (1) {
        printf("Menu:\n");
        printf("1. In-order Traversal\n");
        printf("2. Search Node by ID\n");
        printf("3. Delete Node by ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("In-order Traversal:\n");
                inOrder(root);
                printf("\n");
                break;
            case 2:
                printf("Enter ID to search: ");
                scanf("%s", searchID);
                struct BinaryTreeNode* foundNode = searchNode(root, searchID);
                if (foundNode != NULL) {
                    printf("Node with ID %s found: %s, %s, %s, %s\n", searchID, foundNode->ID, foundNode->berat, foundNode->kotaAsal, foundNode->kotaTujuan);
                } else {
                    printf("Node with ID %s not found.\n", searchID);
                }
                break;
            case 3:
                printf("Enter ID to delete: ");
                scanf("%s", searchID);
                root = deleteNode(root, searchID);
                printf("Node with ID %s deleted, if it existed.\n", searchID);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
