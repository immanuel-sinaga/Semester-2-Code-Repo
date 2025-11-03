#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct nodeDataMahasiswa {
	char nama[100];
	char nilai;
	struct nodeDataMahasiswa *next;
	struct nodeDataMahasiswa *prev;
};

struct nodeDataMahasiswa *head = NULL;
struct nodeDataMahasiswa *tail = NULL;

void insertAtHead(char nama[], char nilai){
	struct nodeDataMahasiswa *newNode = (struct nodeDataMahasiswa*) malloc(sizeof(struct nodeDataMahasiswa));
	
		strcpy(newNode->nama, nama);
		newNode->nilai = nilai;
		newNode->next = NULL;
		newNode->prev = NULL;
		
	if (head == NULL){
		newNode = head;
		newNode = tail;
	}else{
		head->prev = newNode;
		newNode->next = head;
		newNode = head;
	}
}

void displaySort(){
	struct node 
	
}

void display(){
	
	struct nodeDataMahasiswa *curr = head;
	
	while(curr != NULL){
		printf("Nama: %s\n", curr->nama);
		printf("Nilai: %c\n", curr->nilai);
		printf("\n");
		curr = curr->next;
	}
	
	
	
}

int main(){
	
	
	insertAtHead("Sahroni", 'C');
	insertAtHead("Akabar", 'A');
	insertAtHead("Ali", 'B');
	insertAtHead("Puan", 'E');
	
	display();

	
	
	
	
	return 0;
}




