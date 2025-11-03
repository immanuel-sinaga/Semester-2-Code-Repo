#include <stdio.h>
#include <stdlib.h>

struct tnode{
    int value;
    struct tnode *next;
}tnode;

struct tnode *head = NULL;
struct tnode *tail = NULL;

void deleteAtHead(){
    if (head == NULL){
        printf("No Head node\n");
    }else if (head->next == NULL){
        printf("Deleting Head and Tail\n");
        head = NULL;
        tail = NULL;
    }else{
        head = head->next;
    }
}

void deleteAtTail(){
    struct tnode *curr = head;

    if (curr == NULL){
        printf("No nodes available\n");
    }else if (curr->next == NULL){
        printf("Deleting Head and Tail\n");
        head = NULL;
        tail = NULL;
    }else{
        while (curr->next->next != NULL){
            curr = curr->next;
        }
        curr->next = NULL;

        tail = curr;
    }
}

void deleteAtMiddle(int dataValueToDelete){
    struct tnode *curr = head;
    int isFound = 0;

    if (curr == NULL){
        printf("No nodes available\n");
        return;
    }
    
    while (curr->next != NULL){
        if (curr->value == dataValueToDelete){
            isFound = 1;
            break;
        }
        curr = curr->next;
    }

    if (isFound == 1){
        curr = head;

        if (curr->value == dataValueToDelete){
            printf("Data found at Head, deleting Head\n");
            deleteAtHead();
            return;
        }
        
        while (curr->next->value != dataValueToDelete){
            curr = curr->next;
        }
        curr->next = curr->next->next;
    }else if (curr->value == dataValueToDelete){
        if (head->next == NULL){
            deleteAtHead();
            return;
        }
        
        printf("Data found at Tail, deleting Tail\n");
        deleteAtTail();
    }else{
        printf("Data not found\n");
    }  
}

int main(){

    // Declare nodes;
    struct tnode *one;
    struct tnode *two;
    struct tnode *three;
    struct tnode *four;
    struct tnode *five;
    struct tnode *six;
    struct tnode *seven;

    //Allocate memory
    one = (struct tnode*) malloc(sizeof(struct tnode));
    two = (struct tnode*) malloc(sizeof(struct tnode));
    three = (struct tnode*) malloc(sizeof(struct tnode));
    four = (struct tnode*) malloc(sizeof(struct tnode));
    five = (struct tnode*) malloc(sizeof(struct tnode));
    six = (struct tnode*) malloc(sizeof(struct tnode));
    seven = (struct tnode*) malloc(sizeof(struct tnode));

    // Assign Value
    one->value = 1;
    two->value = 2;
    three->value = 3;
    four->value = 4;
    five->value = 5;
    six->value = 6;
    seven->value = 7;

    //Assign Next
    one->next = two;
    two->next = three;
    three->next = four;
    four->next = five;
    five->next = six;
    six->next = seven;
    seven->next = NULL;

    //Assign head to first node;
    head = one;

    deleteAtHead();
    deleteAtTail();
    deleteAtMiddle(3);

    // Print all nodes
    struct tnode *curr = head;

    int i = 1;

    while (curr != NULL) {
        printf("The value  of node %d is %d\n", i, curr->value);
        curr = curr->next;
        i++;
    }
    
    //Free allocated memory
    free(one);
    free(two);
    free(three);
    free(four);
    free(five);
    free(six);
    free(seven);
    free(curr);


    return 0;
}