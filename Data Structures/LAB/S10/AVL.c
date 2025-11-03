#include <stdio.h>
#include <stdlib.h>

struct node {
    int nilai;
    struct node *left;
    struct node *right;
    int height;
};

int max(int a, int b) {
    return (a > b) ? a : b;
}

int height(struct node *N) {
    if (N == NULL)
        return 0;  
    return N->height;
}

struct node *newNode(int nilai) {
    struct node *node = (struct node *)malloc(sizeof(struct node));
    node->nilai = nilai;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return (node);
}

struct node *rightRotate(struct node *y) {
    struct node *x = y->left;
    struct node *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

struct node *leftRotate(struct node *x) {
    struct node *y = x->right;
    struct node *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int getBalance(struct node *N) {
    if (N == NULL)
    return 0;
    return height(N->left) - height(N->right);
}

struct node *insertNode(struct node *node, int nilai) {
    if (node == NULL) 
        return (newNode(nilai));


    if (nilai < node->nilai) 
        node->left  = insertNode(node->left, nilai);
    else if (nilai > node->nilai) 
        node->right = insertNode(node->right, nilai);
    else
        return node;


    node->height = 1 + max(height(node->left),height(node->right));

    int balance = getBalance(node);
    if (balance > 1 && nilai < node->left->nilai)
        return rightRotate(node);  

    if (balance < -1 && nilai > node->right->nilai)
        return leftRotate(node);

    if (balance > 1 && nilai > node->left->nilai) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && nilai < node->right->nilai) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void travPreOrder(struct node *root) {
    if (root != NULL) {
        printf("%d ", root->nilai);
        travPreOrder(root->left);
        travPreOrder(root->right);
    }
}

void search(struct node *root, int nilai){
	
	while(root->left != NULL && root->right != NULL){
		if(nilai > root->nilai){
			search(root->right, nilai);
		}else if(nilai < root->nilai){
			search(root->left, nilai);	
		} else if(nilai == root->nilai){
			printf("Nilai %d ada", root->nilai);
			return;
		} else{
			return;
		}
	}
	return;
}

int main() {
    struct node *root = NULL;
    
    root = insertNode(root, 12);
    root = insertNode(root, 13);
    root = insertNode(root, 14);
    root = insertNode(root, 15);


    printf("Setelah insert dan traversal Preorder: ");
	travPreOrder(root);
    
//    search(root, 12);

    return 0;
}