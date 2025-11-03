// Sumber geeksforgeeks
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
    struct tnode *next;
    struct tnode *prev;
};

// Global Variabel Head dan Tail
struct tnode *head = NULL;
struct tnode *tail = NULL;

// Fungsi insert head untuk menambah data
void insert(char name[], struct birthdate date) {
    // untuk mengalokasikan newnode
    struct tnode *newNode = (struct tnode*) malloc(sizeof(struct tnode));

// untuk masukan newnode menjadi name
    strcpy(newNode->name, name);\
    // untuk memasukan newnodenya menjadi date
    newNode->date = date;
    // newnode dot nextnya menjadi head
    newNode->next = head;
    // newnode dot prev menjadi NULL
    newNode->prev = NULL;
// untuk memasukan node berikutnya
    if (head != NULL) {
        head->prev = newNode;
    }
    head = newNode;
// ketika data itu satu satunya
    if (tail == NULL) {
        tail = head;
    }
}

// Fungsi delete at head
void deleteAtHead() {
// Cek ada data siswa atau tidak
    if (head == NULL) {
        printf("Belum ada data siswa\n");
    } 
// Cek jika hanya satu data
    else if (head->next == NULL) {
        printf("Data siswa telah dihapus\n");
        head = NULL;
        tail = NULL;
    } else 
// Atur head baru jika data ada dan tidak hanya satu
    {
        head = head->next;
        head->prev = NULL;
    }
}

// Fungsi delete at tail
void deleteAtTail() {
// Cek ada data siswa atau tidak
    if (tail == NULL) {
        printf("Belum ada data siswa\n");
    } 
// Cek jika hanya satu data
    else if (tail->prev == NULL) {
        printf("Data siswa telah dihapus\n");
        tail = NULL;
    } else 
// Atur tail baru jika data ada dan tidak hanya satu
    {
        tail = tail->prev;
        tail->next = NULL;
    }
}

// Fungsi delete at mid
void deleteAtMiddle(char dataNameToDelete[]) {
    struct tnode *curr = head;
    int isFound = 0;
// Cek jika head empty berarti belum ada data
    if (curr == NULL) {
        printf("Belum ada data siswa\n");
        return;
    }
// Looping search nama
    while (curr != NULL) {
        if (strcmp(curr->name, dataNameToDelete) == 0) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }
// Delete 3 kondisi
    if (isFound == 1) {
// Jika di head
        if (curr == head) {
            printf("Data siswa telah dihapus\n");
            deleteAtHead();
            return;
        } 
// Jika di tail 
        else if (curr == tail) {
            printf("Data siswa telah dihapus\n");
            deleteAtTail();
            return;
        } 
// Jika di middle
        else {
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
            free(curr);
        }
    } 
// Jika tidak ketemu
    else {
        printf("Nama tidak ada\n");
    }
}

// Fungsi display
void display() {
    struct tnode *curr = head;

    int i = 1;

// Looping semua linked list
    while (curr != NULL) {
        printf("Nama: %s\n", curr->name);
        printf("Tanggal lahir: %d/%d/%d\n", curr->date.day, curr->date.month, curr->date.year);
        curr = curr->next;
        i++;
    }
}

int main() {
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
        insert(name, date);
    } while (1);

//mengambil input dari user seperti nama dan tanggal lahir sampai user menginput -1 untuk di delete

    do {
        printf("Masukan nama yang ingin dihapus (masukan '-1' untuk keluar): ");
        scanf(" %[^\n]", name);
        if (strcmp(name, "-1") == 0) {
            break;
        }
        deleteAtMiddle(name);
    } while (1);

// Panggil fungsi diplay
    display();

    return 0;
}