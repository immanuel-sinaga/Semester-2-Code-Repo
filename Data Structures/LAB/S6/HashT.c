#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define size array 100
#define SIZE 100

// Struct untuk tipe data tanggal lahir
struct birthdate {
    int day;
    int month;
    int year;
};

// Struct jenis data yang ingin disimpan
struct StudentData {
    char name[100];
    struct birthdate date;
};

// Declare hash table
struct StudentData *hashTable[SIZE];

// Fungsi insert ke hash table dan meng assign index ke data tersebut
int insert(char name[], struct birthdate date) {
// Rumus mencari hash index
    int hashIndex = (date.day + date.month + date.year) % SIZE;
    while (hashTable[hashIndex] != NULL) {
        hashIndex = (hashIndex + 1) % SIZE;
    }
// Memasukan data ke dalam array
    struct StudentData *newStudent = (struct StudentData*) malloc(sizeof(struct StudentData));
    strcpy(newStudent->name, name);
    newStudent->date = date;
    hashTable[hashIndex] = newStudent;
    return hashIndex;
}

// Fungsi delete nama
int delete(char name[], struct birthdate date) {
// Memprediksi index dengan rumus mencari index
    int hashIndex = (date.day + date.month + date.year) % SIZE;
// Jika index kosong
    if (hashTable[hashIndex] == NULL)
        return -1;
// Mengecek isi array di index tersebut
    if (strcmp(hashTable[hashIndex]->name, name) == 0) {
        free(hashTable[hashIndex]); 
        hashTable[hashIndex] = NULL;
        return hashIndex;
    }
//jika tidak sama, akan dilakukan linear search
    for (int i = hashIndex + 1; i != hashIndex; i = (i + 1) % SIZE) {
        if (hashTable[i] != NULL && strcmp(hashTable[i]->name, name) == 0) {
            free(hashTable[i]); 
            hashTable[i] = NULL;
            return i;
        }
    }

    return -1;
}


void display() {
    for (int i = 0; i < SIZE; i++) {
        if (hashTable[i] != NULL) {
            printf("Nama: %s\n", hashTable[i]->name);
            printf("Tanggal lahir: %d/%d/%d\n", hashTable[i]->date.day, hashTable[i]->date.month, hashTable[i]->date.year);
            printf("Index: %d\n", i);
        }
    }
}

int main() {
    char name[100];
    struct birthdate date;
//mengambil input dari user seperti nama dan tanggal lahir sampai user menginput -1 
    do {
        printf("Masukkan nama siswa (masukkan '-1' untuk keluar): ");
        scanf(" %[^\n]", name);
        if (strcmp(name, "-1") == 0) {
            break;
        }
        printf("Masukkan tanggal lahir siswa (dd/mm/yyyy): ");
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
        printf("Masukkan tanggal lahir siswa (dd/mm/yyyy): ");
        scanf("%d/%d/%d", &date.day, &date.month, &date.year);
        delete(name, date);
    } while (1);
// Panggil fungsi display
    display();

    return 0;
}
