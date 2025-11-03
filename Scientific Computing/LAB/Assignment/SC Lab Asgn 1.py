# Immanuel Sinaga - 2702286412

import numpy as np

aug = np.array([[3, -1, 4, 2],
               [17, 2, 1, 14],
               [1, 12, -7, 54]], dtype = float)

def gauss_elim (A):
    for i in range(len(A)): #Looping setiap baris matriks A
        currDiag = A[i][i] #Set diagonal pada baris ke-i
        for j in range(len(A[i])): #Looping untuk membagi seluruh baris dengan diagonal baris
            A[i][j] = A[i][j] / currDiag
        currDiag = A[i][i] #Refresh nilai diagonal baris yang baru
        for k in range(i + 1, len(A)): #Looping untuk membuat matriks segitiga atas(jika sudah di baris terakhir akan di skip karena i=2, len(A)=3, 2+1!<3)
            lmbda = A[k][i] / currDiag #Set lambda berdasarkan pivot diagonal i dan baris i+1
            for j in range(len(A[i])): #Looping rumus pengurangan nilai dengan lambda agar menjadi matriks segitiga atas
                A[k][j] = A[k][j] - (lmbda * A[i][j])
    return back_subs(A)

def back_subs(A):
    x = [0 for i in range(len(A))] #Declare array sebesar jumlah variabel/baris matriks input
    x[len(A) - 1] = A[len(A) - 1][len(A)] #set nilai variabel terbawah untuk memulai loop
    for i in range(len(A) - 2, -1, -1): #Looping untuk substitusi nilai variabel diketahui
        jumlahDiketahui = 0 #Inisialisasi variabel nilai yang diketahui
        for j in range(i + 1, len(A)): #Looping penambahan semua konstanta dikali variabel yang telah diketahui
            jumlahDiketahui = jumlahDiketahui + A[i][j] * x[j] 
        x[i] = A[i][len(A)] - jumlahDiketahui #Pindahkan variabel nilai yang diketahui untuk mencari nilai variabel yang ingin diketahui
    return x

for i in range(len(aug)): #Looping untuk print variabel
    print("x%d : %.5f" %(i + 1, gauss_elim(aug)[i]))