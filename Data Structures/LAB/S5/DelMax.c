#include <stdio.h>
#include <stdlib.h>

struct tnode {
    int data;
    struct tnode *left;
    struct tnode *right;
};

struct tnode *tree = NULL;
struct tnode *insert(struct tnode*, int);
void inorder(struct tnode*);
int max(struct tnode*);
void delete(struct tnode*, int);

struct tnode *insert(struct tnode *tree, int val){
    struct tnode *newnode, *ptr, *parentptr;
    newnode = (struct tnode*) malloc(sizeof(struct tnode));

    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;

    if (tree == NULL){
        tree = newnode;
    } else {
        parentptr = NULL;
        ptr = tree;

        while (ptr != NULL){
            parentptr = ptr;

            if(val < ptr->data){
                ptr = ptr->left;
            } else{
                ptr = ptr->right;
            }
        }

        if (val < parentptr->data){
            parentptr->left = newnode;
        } else {
            parentptr->right = newnode;
        }
    }
    
    return tree;
}

void inorder(struct tnode *tree){
    if (tree != NULL){
        inorder(tree->left);
        printf(" %d ", tree->data);
        inorder(tree->right);
    }
}

int max(struct tnode *tree){
    if (tree == NULL) {
        printf("Tree kosong\n");
        return -1;
    }

    struct tnode *curr = tree;

    while (curr->right != NULL) {
        curr = curr->right;
    }// Nilai maks akan ada di leaf yang paling kanan

    printf("\nNilai max adalah: %d\n", curr->data);

    return curr->data;
}

void delete(struct tnode *tree, int val){
    struct tnode *parent = NULL;
    struct tnode *current = tree;

    while (current != NULL && current->data != val) {
        parent = current;
        if (val < current->data)
            current = current->left;
        else
            current = current->right;
    }// serach

    if (current == NULL) {
        printf("Nilai %d tidak ada dalam tree\n", val);
        return;
    }
    // jika di tidak ada children
    if (current->left == NULL && current->right == NULL) {
        if (current == tree) {
            tree = NULL;
            return;// ada di root
        } else {
            if (parent->left == current)// ada di leaf
                parent->left = NULL;
            else
                parent->right = NULL;
            return;
        }
    }
    //ada children tapi hanya satu
    else if (current->left == NULL || current->right == NULL) {
        struct tnode *child;
        if (current->left != NULL) {
            child = current->left;
        } else {
            child = current->right;
        }// cek dan assign di kanan atau kiri

        if (current == tree) {
            tree = child;// di root
            return;
        } else {// di kanan atau kiri
            if (parent->left == current){
                parent->left = child;
            } else {
                parent->right = child;
            }
            return;
        }
    }
}


int main(){

    tree = insert(tree, 3);
    tree = insert(tree, 7);
    tree = insert(tree, 1);
    tree = insert(tree, 4);
    printf("Sebelum delete\n");
    inorder(tree);
    delete(tree, 4);
    printf("\nSetelah delete\n");
    inorder(tree);
    max(tree);

    return 0;
}
