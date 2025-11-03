#include <stdio.h>
#include <stdlib.h>

int main(){

    int *px = (int *) malloc(sizeof(int));
    int *pc = (char *) malloc(sizeof(char));

    *px = 205;
    *pc = 'A';

    printf("%d %c\n", *px, *pc);
    printf("%p %p\n", &px, &pc);
    
    free(px);
    free(pc);

    printf("%d %c\n", *px, *pc);
    printf("%p %p\n", &px, &pc);
    // printf pertama terjadi sebelum fungsi free() untuk px dan pc yang berarti memori masih teralokasi untuk variabel tersebut
    // sementara printf kedua terjadi setelah fungsi free() yang berarti memori tidak lagi teralokasi untuk px dan pc, dan sudah bisa digunakan lagi


    return 0;
}