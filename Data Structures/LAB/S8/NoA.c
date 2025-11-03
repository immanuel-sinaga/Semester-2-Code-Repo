#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct dataTransaksi {
    int ID;
    float berat;
    char kotaAsal;
    char kotaTujuan;
};

struct tnode {
    struct dataTransaksi dataKonsumen;
    struct tnode *next;
    struct tnode *prev;
};

struct tnode *head = NULL;
struct tnode *tail = NULL;

void insert(struct dataTransaksi data) {
    struct tnode *newNode = (struct tnode*) malloc(sizeof(struct tnode));
    newNode->dataKonsumen = data;
    newNode->next = head;
    newNode->prev = NULL;

    if (head != NULL) {
        head->prev = newNode;
    }
    head = newNode;

    if (tail == NULL) {
        tail = newNode;
    }
}

void deleteAtHead() {
    if (head == NULL) {
        printf("Belum ada data\n");
    } 
    else if (head->next == NULL) {
        printf("Data telah dihapus\n");
        head = NULL;
        tail = NULL;
    } else {
        head = head->next;
        head->prev = NULL;
    }
}

void deleteAtTail() {
    if (tail == NULL) {
        printf("Belum ada data\n");
    } 
    else if (tail->prev == NULL) {
        printf("Data telah dihapus\n");
        tail = NULL;
    } else {
        tail = tail->prev;
        tail->next = NULL;
    }
}

void deleteAtMiddle(int IDtoDelete) {
    struct tnode *curr = head;
    int isFound = 0;
    if (curr == NULL) {
        printf("Belum ada data\n");
        return;
    }
    while (curr != NULL) {
        if (IDtoDelete == curr->dataKonsumen.ID) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }
    if (isFound == 1) {
        if (curr == head) {
            printf("Data telah dihapus\n");
            deleteAtHead();
            return;
        } 
        else if (curr == tail) {
            printf("Data telah dihapus\n");
            deleteAtTail();
            return;
        } 
        else {
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
            free(curr);
        }
    } 
    else {
        printf("ID tidak ada\n");
    }
}

void search(int IDtoSearch) {
    struct tnode *curr = head;
    int isFound = 0;
    if (curr == NULL) {
        printf("Belum ada data\n");
        return;
    }
    while (curr != NULL) {
        if (IDtoSearch == curr->dataKonsumen.ID) {
            isFound = 1;
            break;
        }
        curr = curr->next;
    }
    if (isFound == 1) {
        printf("ID: %d\n", curr->dataKonsumen.ID);
        printf("Berat: %f\n", curr->dataKonsumen.berat);
        printf("Kota Asal: %c\n", curr->dataKonsumen.kotaAsal);
        printf("Kota Tujuan: %c\n", curr->dataKonsumen.kotaTujuan);
    } else{
        printf("Data tidak ditemukan\n");
    }
}

void display() {
    struct tnode *curr = head;

    int i = 1;

    while (curr != NULL) {
        printf("ID: %d\n", curr->dataKonsumen.ID);
        printf("Berat: %f\n", curr->dataKonsumen.berat);
        printf("Kota Asal: %c\n", curr->dataKonsumen.kotaAsal);
        printf("Kota Tujuan: %c\n", curr->dataKonsumen.kotaTujuan);
        curr = curr->next;
        i++;
    }
}

void displaySmallest() {
    struct tnode *curr = head;
    if (curr == NULL) {
        printf("Belum ada data\n");
        return;
    }
    
    struct tnode *smallestNode = head;
    float smallestWeight = head->dataKonsumen.berat;
    
    while (curr != NULL) {
        if (curr->dataKonsumen.berat < smallestWeight) {
            smallestWeight = curr->dataKonsumen.berat;
            smallestNode = curr;
        }
        curr = curr->next;
    }

    printf("Pengiriman dengan berat terkecil adalah\n");
    printf("ID: %d\n", smallestNode->dataKonsumen.ID);
    printf("Berat: %f\n", smallestNode->dataKonsumen.berat);
    printf("Kota Asal: %c\n", smallestNode->dataKonsumen.kotaAsal);
    printf("Kota Tujuan: %c\n", smallestNode->dataKonsumen.kotaTujuan);
}

void displayBiggest() {
    struct tnode *curr = head;
    if (curr == NULL) {
        printf("Belum ada data\n");
        return;
    }
    
    struct tnode *biggestNode = head;
    float biggestWeight = head->dataKonsumen.berat;
    
    while (curr != NULL) {
        if (curr->dataKonsumen.berat > biggestWeight) {
            biggestWeight = curr->dataKonsumen.berat;
            biggestNode = curr;
        }
        curr = curr->next;
    }

    printf("Pengiriman dengan berat terbesar adalah\n");
    printf("ID: %d\n", biggestNode->dataKonsumen.ID);
    printf("Berat: %f\n", biggestNode->dataKonsumen.berat);
    printf("Kota Asal: %c\n", biggestNode->dataKonsumen.kotaAsal);
    printf("Kota Tujuan: %c\n", biggestNode->dataKonsumen.kotaTujuan);
}

void displayBigToSmall() {
    struct tnode *curr = head;
    if (curr == NULL) {
        printf("Belum ada data\n");
        return;
    }

    int total = 0;
    while (curr != NULL) {
        total++;
        curr = curr->next;
    }

    struct tnode *nodeArray[total];
    curr = head;
    for (int i = 0; i < total; i++) {
        nodeArray[i] = curr;
        curr = curr->next;
    }

    for (int i = 0; i < total - 1; i++) {
        int maxNodeIdx = i;
        for (int j = i + 1; j < total; j++) {
            if (nodeArray[j]->dataKonsumen.berat > nodeArray[maxNodeIdx]->dataKonsumen.berat) {
                maxNodeIdx = j;
            }
        }
        if (maxNodeIdx != i) {
            struct tnode *temp = nodeArray[i];
            nodeArray[i] = nodeArray[maxNodeIdx];
            nodeArray[maxNodeIdx] = temp;
        }
    }

    for (int i = 0; i < total; i++) {
        printf("ID: %d\n", nodeArray[i]->dataKonsumen.ID);
        printf("Berat: %f\n", nodeArray[i]->dataKonsumen.berat);
        printf("Kota Asal: %c\n", nodeArray[i]->dataKonsumen.kotaAsal);
        printf("Kota Tujuan: %c\n", nodeArray[i]->dataKonsumen.kotaTujuan);
    }
}


void displayMostKotaTujuan() {
    struct tnode *curr = head;
    if (curr == NULL) {
        printf("Belum ada data\n");
        return;
    }

    int kotaTujuanData[9] = {0};

    while (curr != NULL) {
        if (curr->dataKonsumen.kotaTujuan >= 'a' && curr->dataKonsumen.kotaTujuan <= 'i') {
            kotaTujuanData[curr->dataKonsumen.kotaTujuan - 'a']++;
        }
        curr = curr->next;
    }

    int mostCount = 0;
    char mostKotaTujuan = 'a';
    for (int i = 0; i < 9; i++) {
        if (kotaTujuanData[i] > mostCount) {
            mostCount = kotaTujuanData[i];
            mostKotaTujuan = 'a' + i;
        }
    }

    printf("Kota: %c, jumlah: %d\n", mostKotaTujuan, mostCount);
}

void saveFile() {
    FILE *file = fopen("Data.txt", "w");
    if (file == NULL) {
        printf("Gagal membuat file\n");
        return;
    }
    struct tnode *curr = head;
    while (curr != NULL) {
        fprintf(file, "ID: %d\n", curr->dataKonsumen.ID);
        fprintf(file, "Berat: %f\n", curr->dataKonsumen.berat);
        fprintf(file, "Kota Asal: %c\n", curr->dataKonsumen.kotaAsal);
        fprintf(file, "Kota Tujuan: %c\n\n", curr->dataKonsumen.kotaTujuan);
        curr = curr->next;
    }
    fclose(file);
    printf("Data saved to Data.txt\n");
}

int main(){

    struct dataTransaksi dataKonsumen;

    dataKonsumen.ID = 001;
    dataKonsumen.berat = 0.7;
    dataKonsumen.kotaAsal = 'a';
    dataKonsumen.kotaTujuan = 'f';
    insert(dataKonsumen);

    dataKonsumen.ID = 002;
    dataKonsumen.berat = 8;
    dataKonsumen.kotaAsal = 'c';
    dataKonsumen.kotaTujuan = 'a';
    insert(dataKonsumen);

    dataKonsumen.ID = 003;
    dataKonsumen.berat = 3;
    dataKonsumen.kotaAsal = 'd';
    dataKonsumen.kotaTujuan = 'f';
    insert(dataKonsumen);

    dataKonsumen.ID = 004;
    dataKonsumen.berat = 2;
    dataKonsumen.kotaAsal = 'b';
    dataKonsumen.kotaTujuan = 'g';
    insert(dataKonsumen);

    // display();

    // displaySmallest();

    // displayBiggest();

    // displayBigToSmall();

    // displayMostKotaTujuan();

    // saveFile();


    return 0;
}

