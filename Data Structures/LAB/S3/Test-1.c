#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>

struct tnode {
    int value;
    struct tnode *next;
    struct tnode *prev;
} *head = NULL, *tail = NULL, *curr;

/*
Pseudocode pushHead(int angka)
1. Alokasi curr
2. Masukan input angka ke curr
3. Cek head NULL
4. Jika NULL curr menjadi head dan tail
5. Jika tidak next nya curr menjadi head, prev nya head menjadi curr, curr menjadi head baru
*/

void pushHead(int angka) {
    curr = (struct tnode *)malloc(sizeof(struct tnode));
    curr->value = angka;
    curr->next = curr->prev = NULL;

    if (!head) {
        head = tail = curr;
    }else{
        curr->next = head;
        head->prev = curr;
        head = curr;
    }
}

/*
Pseudocode pushTail(int angka)
1. Alokasi curr
2. Masukan input angka ke curr
3. Masukan next dan prev curr menjadi NULL
4. Cek jika head NULL
5. Jika NULL head dan tail menjadi curr
6. Jika tidak prev nya curr menjadi tail yang lama
7. next nya tail lama menjadi curr
8. curr menjadi tail baru

*/
void pushTail(int angka) {
    curr = (struct tnode *)malloc(sizeof(struct tnode));
    curr->value = angka;
    curr->next = curr->prev = NULL;

    if (!head) {
        head = tail = curr;
    } else {
        curr->prev = tail;
        tail->next = curr;
        tail = curr;
    }
}

/*
Pseudocode pushMiddle(int angka)
1. Cek head NULL 
2. Jika NULL lakukan push head biasa dan return
3. Set curr menjadi 
*/

void pushMiddle(int angkaInsert, int angkaPosisi) {
    if (!head) {
        pushHead(angkaInsert);
        return;
    }

    curr = head;

    while (curr && curr->value != angkaPosisi) {
        curr = curr->next;
    }

    if (!curr) {
        pushTail(angkaInsert);
    } else {
        struct tnode *newNode = (struct tnode *)malloc(sizeof(struct tnode));
        newNode->value = angkaInsert;
        newNode->prev = curr;
        newNode->next = curr->next;

        if (curr->next) {
            curr->next->prev = newNode;
        } else {
            tail = newNode;
        }

        curr->next = newNode;
    }
}

/*

Pseudocode delete(int angka)

1.

2.

3.

...etc.

*/

void delete(int angka) {
    if (!head) {
        printf("kosong\n");
        return;
    }

    struct tnode *curr = head;

    while (curr != NULL && curr->value != angka) {
        curr = curr->next;
    }

    if (!curr) {
        printf("nilai %d tidak ditemukan\n", angka);
        return;
    }

    if (curr == head) {
        head = head->next;
        if (head) {
            head->prev = NULL;
        } else {
            tail = NULL;
        }
    } else if (curr == tail) {
        tail = tail->prev;
        tail->next = NULL;
    } else {
        curr->prev->next = curr->next;
        curr->next->prev = curr->prev;
    }
}


int main() {
    pushHead(3);
    pushHead(4);
    pushTail(12);
    pushTail(23);
    pushMiddle(8, 12);
    pushMiddle(2, 4);
    delete (23);
    delete (8);

    // CETAK LINKED LIST
    // 4 2 3 12
    printf("-----akses dari head-----\n");

    struct tnode *curr = head;

    int i = 1;

    printf("Alamat head: %p\n", head);
    printf("Alamat tail: %p\n\n", tail);

    while (curr != NULL){
        printf("Nilai node ke-%d: %d\n", i, curr->value);
        printf("Alamat node ke-%d: %p\n", i, curr);
        printf("Isi prev node ke-%d: %p\n", i, curr->prev);
        printf("Isi next node ke-%d: %p\n\n", i, curr->next);

        curr = curr->next;
        i = i + 1;
    }
}