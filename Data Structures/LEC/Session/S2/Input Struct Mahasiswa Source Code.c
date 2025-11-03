#include <stdio.h>

typedef struct struct_mahasiswa{
    int nim;
    char nama[100];
    char asal[100];
    char kota[100];
}struct_mahasiswa;

int main()
{
    int n;
    scanf("%d",&n);
    struct_mahasiswa mahasiswa[n];
    
    for(int i=0; i< n;i++){
        scanf("%d", &mahasiswa[i].nim);
        scanf("%s", mahasiswa[i].nama);
        scanf("%s", mahasiswa[i].asal);
        scanf("%s", mahasiswa[i].kota);
    }

    return 0;
}
