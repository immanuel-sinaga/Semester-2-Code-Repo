#include<stdio.h>
#include<string.h>

struct Alamat{
    char Kota[100];
    char almt[100];
};// ini struct alamat yang terdiri dari data string kota dan string alamat (almt)

struct Mahasiswa{
    char Nama[100];
    char Nim[100];
    float IPK;
    struct Alamat alamat_mhs[2];
};// ini struct mahasiswa yang terdiri dari data string nama, string nim, float ipk, dan variabel alamat_mhs yang tipe datanya dari struct alamat diatas, 
//variabel alamat_mhs juga merupakan array yang menyimpan dua variasi dari tipe data alamat(alamat rumah dan alamat kos)

int main(){

    struct Mahasiswa mhs1 = {"Budi",
    "1005",3.15f,{{"Palembang","Jl. Indah no 7"},
    {"Jakarta","Jl. Rawa Belong no 25"}}};// ini declare data dengan nama variabel mhs1 dengan tipe data mahasiswa dan mengisi variabelnya

    //strcpy(mhs1.alamat_mhs[1].Alamat_lengkap,"Jl. U no 3"); Alamat_lengkap bukan merupakan variabel yang ada di struct Alamat, 
    //jadi diubah menjadi almt yang merupakan variabel yang ada di struct Alamat

    strcpy(mhs1.alamat_mhs[1].almt,"Jl. U no 3");// ini memasukan string "Jl. U no 3" kedalam variabel mhs1 bagian alamat array kedua yaitu alamat kos

    printf("Alamat Rumah : %s\n",mhs1.alamat_mhs[0]. almt);
    printf("Alamat Kos : %s\n",mhs1.alamat_mhs[1]. almt);// dua line tersebut mengoutput variabel mhs1 bagian alamat array pertama dan kedua yaitu alamat rumah dan kos

    getchar();

    return 0;
}
