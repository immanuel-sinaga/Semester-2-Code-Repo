#include <stdio.h>
#include <stdlib.h>

struct node{
    int value;
    struct node *next;
    };
    
struct node *head = NULL;

int main(){
    struct node *newNode, *curr;
    int num, i, n;

    printf("Input data: ");
    scanf("%d", &num);

    while(num != -1){
        newNode = (struct node*) malloc(sizeof(struct node));
        newNode->value = num;
        if(head == NULL){
            head = newNode;
            head->next = NULL;
        }else{
            newNode->next = head->next;
            head->next = newNode;
        } 
        
        printf("Input data: ");
        scanf("%d", &num);
    }

    
    curr = head;

    i = 1;

    while (curr != NULL){
        printf("Nilai node ke-%d adalah %d\n", i, curr->value);
        curr = curr->next;
        i++;
    }
    

    return 0;
}