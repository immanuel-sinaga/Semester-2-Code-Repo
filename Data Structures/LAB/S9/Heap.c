#include <stdio.h>

int size = 0; // Variable global ukuran array

void swap(int *a, int *b) // Fungsi swap variable untuk fungsi heapify, delete, dan insert
{
    int temp = *b;
    *b = *a;
    *a = temp;
}

void heapify(int array[], int size, int i) { // Fungsi mengubah array menjadi urutan heap-max|| Digunakan juga untuk mengatur ulang heap setelah insert atau delete
    if (size == 1) // Jika hanya ada 1 elemen di heap
    {
        printf("Single element in the heap");
    }
    else
    {
        int largest = i; // Mulai dengan input i (sebuah node non leaf/ parent)
        int l = 2 * i + 1; // Cari left child i
        int r = 2 * i + 2; // Cari right child i
        if (l < size && array[l] > array[largest]) // Bandingkan dan ganti jika lebih besar
        largest = l;
        if (r < size && array[r] > array[largest]) // Bandingkan dan ganti jika lebih besar
        largest = r;
        if (largest != i) // jika terjadi pergantian maka akan di swap dan dipanggil ulang untuk cek child baru yang telah di swap
        {
        swap(&array[i], &array[largest]);
        heapify(array, size, largest);
        }
    }
}

void insert(int array[], int newNum) { // Fungsi untuk memasukan node ke dalam tree dan mengatur ulang urutan posisi heap
    if (size == 0) // Jika bellum ada elemen
    {
        array[0] = newNum;
        size += 1;
    }
    else
    {
        array[size] = newNum; // Memasukan ke index baru paling terakhir (size = index terahkir lama + 1 )
        size += 1; // Mengupdate size ke nilai yang baru
        for (int i = size / 2 - 1; i >= 0; i--) // Memulai dari node non leaf terbawah dan terkanan sampai ke root
        {
        heapify(array, size, i); // Mengurutkan ulang heap
        }
    }
}

void deleteRoot(int array[], int num) { // Fungsi delete array heap
    int i;
    for (i = 0; i < size; i++) { // looping untuk mencari nilai yg ingin di hapus
        if (num == array[i])
        break;
    }

    swap(&array[i], &array[size - 1]); // swap dengan elemen terahkir di array
    size -= 1; // update size
    for (int i = size / 2 - 1; i >= 0; i--) // urutkan ulang heapnya dari node non leaf terkanan bawah sampai ke root
    {
        heapify(array, size, i);// Atur ulang heap
    }
}

void printArray(int array[], int size) { // Print array heap
    for (int i = 0; i < size; ++i)
        printf("%d ", array[i]);
    printf("\n");
}

void printMax(int array[]) { // Print nilai max di root array
    printf("%d\n", array[0]);
}

int main() {
    int maxHeapArray[10];

    insert(maxHeapArray, 3);
    insert(maxHeapArray, 4);
    insert(maxHeapArray, 9);
    insert(maxHeapArray, 5);
    insert(maxHeapArray, 2);
    insert(maxHeapArray, 60);
    insert(maxHeapArray, 76);
    insert(maxHeapArray, 45);
    insert(maxHeapArray, 26);

    printf("Max-Heap array: ");

    printArray(maxHeapArray, size);

    deleteRoot(maxHeapArray, 4);
    deleteRoot(maxHeapArray, 26);
    deleteRoot(maxHeapArray, 9);
    deleteRoot(maxHeapArray, 3);

    printf("After deleting element: ");

    printArray(maxHeapArray, size);

    printf("Max value of the Heap: ");

    printMax(maxHeapArray);

    return 0;
}