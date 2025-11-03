#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct BinaryTreeNode {
    char ID[10];
    char berat[10];
    char kotaAsal[10];
    char kotaTujuan[10];
    int key;
    int height;
    struct BinaryTreeNode *left, *right;
};

int height(struct BinaryTreeNode *N) {
    if (N == NULL)
        return 0;
    return N->height;
}

struct BinaryTreeNode* newNodeCreate(char ID[], char berat[], char kotaAsal[], char kotaTujuan[]) {
    struct BinaryTreeNode* node = (struct BinaryTreeNode*)malloc(sizeof(struct BinaryTreeNode));
    strcpy(node->ID, ID);
    strcpy(node->berat, berat);
    strcpy(node->kotaAsal, kotaAsal);
    strcpy(node->kotaTujuan, kotaTujuan);
    node->key = atoi(ID);
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

struct BinaryTreeNode *rightRotate(struct BinaryTreeNode *y) {
    struct BinaryTreeNode *x = y->left;
    y->left = x->right;
    x->right = y;
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), y->height);
    return x;
}

struct BinaryTreeNode *leftRotate(struct BinaryTreeNode *x){
    struct BinaryTreeNode *y = x->right;
    x->right = y->left;
    y->left = x;
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

int getBalance(struct BinaryTreeNode *N) {
    if (N == NULL)
        return 0;
    return height(N->left) - height(N->right);
}

struct BinaryTreeNode* insertNode(struct BinaryTreeNode* node, char ID[], char berat[], char kotaAsal[], char kotaTujuan[]) {

	if(node == NULL){
		return newNodeCreate(ID, berat, kotaAsal, kotaTujuan);
	}
	if(atoi(ID) < node -> key){
		node -> left = insertNode(node -> left, ID, berat, kotaAsal, kotaTujuan);
	}
	if(atoi(ID) > node -> key){
		node -> right = insertNode(node -> right, ID, berat, kotaAsal, kotaTujuan);
	}
        return node;

    node->height = 1 + (height(node->left) > height(node->right) ? height(node->left) : height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && atoi(ID) < node->left->key)
        return rightRotate(node);

    if (balance < -1 && atoi(ID) > node->right->key)
        return leftRotate(node);

    if (balance > 1 && atoi(ID) > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && atoi(ID) < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void inOrder(struct BinaryTreeNode *root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("%s, %s, %s, %s\n", root->ID, root->berat, root->kotaAsal, root->kotaTujuan);
        inOrder(root->right);
    }
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int balanced(struct BinaryTreeNode *root) {
    if (root == NULL)
        return 1;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (abs(leftHeight - rightHeight) <= 1 && balanced(root->left) && balanced(root->right))
        return 1;

    return 0;
}

int main() {
    struct BinaryTreeNode *root = NULL;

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

    inOrder(root);
    printf("\n");

    if (balanced(root))
        printf("BST is balanced.\n");
    else
        printf("BST is not balanced.\n");

    return 0;
}

