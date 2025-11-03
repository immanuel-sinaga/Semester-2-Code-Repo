#include <stdio.h>

typedef struct tdatakaryawan{
    char name[100];
    int age;
    float height;
}tdatakaryawan;// define struct data

int main(){

    int n, sumHeight=0;
    float avrgHeight;// declare variabel 

    printf("Masukan jumlah data karyawan: ");
    scanf("%d", &n);// meminta ukuran array dengan variabel n

    tdatakaryawan x[n];// declare variabel tipe data sebelumnya dengan jumlah array sebesar n

    printf("Input data karyawan dengan format\n");
    printf("Nama-Umur-Tinggi\n");

    for (int i = 0; i < n; i++){
        scanf("%[^-]-%d-%f", x[i].name, &x[i].age, &x[i].height);
    }// input data

    for (int i = 0; i < n; i++){
        sumHeight=sumHeight + x[i].height;
    }// menjumlahkan semua tinggi yang telah di input

    avrgHeight = (float) sumHeight / n;// mengitung rata rata tinggi

    printf("Rata-rata tinggi karyawan adalah: %f\n", avrgHeight);// menampilkan hasil rata-rata tinggi


    return 0;
}