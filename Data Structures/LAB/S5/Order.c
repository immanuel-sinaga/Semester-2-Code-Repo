#include <stdio.h>
#include <stdlib.h>

int complete_node = 15;

char tree[] = {'A', 'B', 'C', '\0', 'D', 'E', 'F', '\0', '\0', '\0', '\0', 'G', 'H'};

int get_right_child(int index){
    if (tree[index] != '\0' && ((2*index)+2) <= complete_node){
        return (2*index)+2;
    }
    return -1;
}

int get_left_child(int index){
    if (tree[index] != '\0' && ((2*index)+1) <= complete_node){
        return (2*index)+1;
    }
    return -1;
}

void preoder(int index){
    if (index >= 0 && tree[index] != '\0'){
        printf(" %c ", tree[index]);
        preoder(get_left_child(index));
        preoder(get_right_child(index));
    }
}

void inorder(int index){
    if (index >= 0 && tree[index] != '\0'){
        inorder(get_left_child(index));
        printf(" %c ", tree[index]);
        inorder(get_right_child(index));
    }
}

void postorder(int index){
    if (index >= 0 && tree[index] != '\0'){
        postorder(get_left_child(index));
        postorder(get_right_child(index));
        printf(" %c ", tree[index]);
    }
}


int main(){

    printf("PreOrder :\n");
    preoder(0);
    printf("\nInOrder :\n");
    inorder(0);
    printf("\nPostOrder :\n");
    postorder(0);



    
    return 0;
}