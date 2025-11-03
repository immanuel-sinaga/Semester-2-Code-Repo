#include <stdio.h>

int main(){

    float x = 10;
    float *px, **ppx;

    px = &x;
    ppx = &px;

    printf("%.0f\n", **ppx);    // Line ini akan mendisplay nilai dari variabel x dengan format 0 angka dibelakang koma
    printf("%p\n", &px);        // Line ini akan mendisplay alamat dari px(&px) dengan tipe data pointer(%p)
    printf("%p\n", ppx);        // Line ini akan mendisplay nilai dari ppx yang berisi alamat px(&px) yang di assign pada line 9 dengan tipe data pointer(%p)


    return 0;
}