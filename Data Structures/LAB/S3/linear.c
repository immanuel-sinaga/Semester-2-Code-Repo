#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

struct dataItem {
    int data;
    int key;
};

struct dataItem *hashTable[SIZE];

int insert(int data, int key){
    int hashIndex;
    struct dataItem *newItem = (struct dataItem*) malloc(sizeof(struct dataItem));
    newItem->data = data;
    newItem->key = key;

    hashIndex = key % SIZE;
    while (hashTable[hashIndex] != NULL) {
        hashIndex = hashIndex + 1;
    }

    hashTable[hashIndex] = newItem;
    return(hashIndex);
}

void display(){
    int i = 0;
    for (i = 0; i < SIZE; i++) {
        if(hashTable != NULL){
            printf("Key : %d    Data : %d\n", hashTable[i]->key, hashTable[i]->data);
        }
    }  
}



int main(){

    insert(1, 15);
    insert(2, 10);
    insert(3, 20);
    display();


    return 0;
}