#include <stdio.h>

typedef struct tdata{
    int age;
    char name[100];
    float score;
}tdata;// define struct data

int main(){

    int n;

    printf("Masukan jumlah data: ");
    scanf("%d", &n);// meminta ukuran array menggunakan variabel n

    tdata x[n];// declare array

    printf("Input data dengan format\n");
    printf("Umur-Nama-Score\n");

    for (int i = 0; i < n; i++){
        scanf("%d-%[^-]-%f", &x[i].age, x[i].name, &x[i].score);
    }// menginput array
    
    printf("Daftar data: \n");

    for (int i = 0; i < n; i++){
        printf("%d-%s-%.5f", x[i].age, x[i].name, x[i].score);
    }// menampilkan array
  

    return 0;
}