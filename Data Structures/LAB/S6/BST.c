#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct untuk tipe data tanggal lahir
struct birthdate {
    int day;
    int month;
    int year;
};

// Struct linked list
struct tnode {
    char name[100];
    struct birthdate date;
    struct tnode *left;
    struct tnode *right;
};

// Declare tree global dan fungsi fungsi terlebih dahulu
struct tnode *tree = NULL;
struct tnode *insert(struct tnode *tree, char[], struct birthdate);
struct tnode* deleteNode(struct tnode *tree, char[]);

// Fungsi untuk insert yang return nilai tree baru
struct tnode *insert(struct tnode *tree, char name[], struct birthdate date){
// Declare variabel2 yang akan digunakan
    struct tnode *newStudent, *ptr, *parentptr;
    newStudent = (struct tnode*) malloc(sizeof(struct tnode));

// Masukan nilai input kedalam variabel
    strcpy(newStudent->name, name); 
    newStudent->date = date;
    newStudent->left = NULL;
    newStudent->right = NULL;

// Jika tree belum ada
    if (tree == NULL){
        tree = newStudent;
    } 
// Jika sudah ada
    else {
// Mulai dengan meng assign ptr ke tree bagian root dengan parrentnya yang null
        parentptr = NULL;
        ptr = tree;
// Looping sampai tiba ke leaf
        while (ptr != NULL){
// Assign parent baru
            parentptr = ptr;
// Mencari ke anak kiri atau kanan dengan mengecek isi node
            if (strcmp(name , ptr->name) < 0){
                ptr = ptr->left;
            } else{
                ptr = ptr->right;
            }
        }
// Memasukan data baru kedalam tree
        if (0 < strcmp(name, parentptr->name)){
            parentptr->left = newStudent;
        } else {
            parentptr->right = newStudent;
        }
    }
// Return tree baru
    return tree;
}

// Fungsi delete
struct tnode* deleteNode(struct tnode* tree, char name[]) {
// Jika tree belum ada
    if (tree == NULL)
        return tree;
// Recursive dan mengecek ke anak kanan atau kiri
    if (strcmp(name, tree->name) < 0) {
        tree->left = deleteNode(tree->left, name);
        return tree;
    }
    else if (strcmp(name, tree->name) > 0) {
        tree->right = deleteNode(tree->right, name);
        return tree;
    }

// Jika sudah sama, cek anak, jika ada di kanan/kiri/dua duanya
    if (tree->left == NULL) 
// Jika kiri tidak ada
    {
        struct tnode* temp = tree->right;
        free(tree);
        return temp;
    }
// Jika kanan tidak ada
    else if (tree->right == NULL) {
        struct tnode* temp = tree->left;
        free(tree);
        return temp;
    }
// Jika dua duanya ada
    else {
        struct tnode* succParent = tree;
        struct tnode* succ = tree->right;
        while (succ->left != NULL) {
            succParent = succ;
            succ = succ->left;
        }
 
        if (succParent != tree)
            succParent->left = succ->right;
        else
            succParent->right = succ->right;
 
        strcpy(tree->name, succ->name);
        tree->date = succ->date;

        free(succ);
        return tree;
    }
}

// Print data dengan urutan inorder
void inorder(struct tnode *tree){
    if (tree != NULL){
        inorder(tree->left);
        printf("Nama: %s\n", tree->name);
        printf("Tanggal lahir: %d/%d/%d \n", tree->date.day, tree->date.month, tree->date.year);
        inorder(tree->right);
    }
}

int main(){
    char name[100];
    struct birthdate date;

//mengambil input dari user seperti nama dan tanggal lahir sampai user menginput -1 
    do {
        printf("Masukan nama siswa (masukan '-1' untuk keluar): ");
        scanf(" %[^\n]", name);
        if (strcmp(name, "-1") == 0) {
            break;
        }
        printf("Masukan tanggal lahir siswa (dd/mm/yyyy): ");
        scanf("%d/%d/%d", &date.day, &date.month, &date.year);
        tree = insert(tree, name, date);
    } while (1);

//mengambil input dari user seperti nama dan tanggal lahir sampai user menginput -1 untuk di delete

    do {
        printf("Masukan nama yang ingin dihapus (masukan '-1' untuk keluar): ");
        scanf(" %[^\n]", name);
        if (strcmp(name, "-1") == 0) {
            break;
        }else {
            tree = deleteNode(tree, name);
        }
    } while (1);

// Panggil fungsi display
    inorder(tree);



    return 0;
}
