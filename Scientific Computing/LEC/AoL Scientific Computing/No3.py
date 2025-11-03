import numpy as np
import matplotlib.pyplot as plt
import csv



def read_csv(namaFile):
    with open(namaFile, 'r') as fileData:
        temp = csv.reader(fileData)
        bulan = next(temp)
        nilai = next(temp)
        
        bulan = [int(bulan[1:]) for bulan in bulan]
        nilai = [int(nilai) for nilai in nilai]
        
        return bulan, nilai

def gauss_elim(A):
    n = len(A)
    for i in range(n):
        currDiag = A[i][i]
        for j in range(n + 1):
            A[i][j] = A[i][j] / currDiag
        currDiag = A[i][i]
        for k in range(i + 1, n):
            lmbda = A[k][i] / currDiag
            for j in range(n + 1):
                A[k][j] = A[k][j] - (lmbda * A[i][j])

def back_subs(A):
    n = len(A)
    x = [0] * n
    x[n - 1] = A[n - 1][n]
    for i in range(n - 2, -1, -1):
        sum_known = 0
        for j in range(i + 1, n):
            sum_known += A[i][j] * x[j]
        x[i] = A[i][n] - sum_known
    return x

def cubic_LSR(bulan, nilai):
    n = len(bulan)
    sum_x = sum(bulan)
    sum_x2 = sum(x**2 for x in bulan)
    sum_x3 = sum(x**3 for x in bulan)
    sum_x4 = sum(x**4 for x in bulan)
    sum_x5 = sum(x**5 for x in bulan)
    sum_x6 = sum(x**6 for x in bulan)
    sum_y = sum(nilai)
    sum_xy = sum(x * y for x, y in zip(bulan, nilai))
    sum_x2y = sum(x**2 * y for x, y in zip(bulan, nilai))
    sum_x3y = sum(x**3 * y for x, y in zip(bulan, nilai))
    
    A = [
        [sum_x6, sum_x5, sum_x4, sum_x3, sum_x3y],
        [sum_x5, sum_x4, sum_x3, sum_x2, sum_x2y],
        [sum_x4, sum_x3, sum_x2, sum_x, sum_xy],
        [sum_x3, sum_x2, sum_x, n, sum_y]
    ]
    
    gauss_elim(A)
    koefisien = back_subs(A)
    return koefisien

def storageEq(G, P, x):
    return G - P(x)

def crossingPoint(x_nilai, y_nilai):
        for i in range(len(x_nilai) - 1):
            if y_nilai[i] * y_nilai[i + 1] < 0:
                x_root = x_nilai[i]
                return x_root
        return 'NaN'
    
def finalEq():
    bulan, nilai = read_csv('aol_data.csv')

    koefisien = cubic_LSR(bulan, nilai)

    P = lambda m: (koefisien[0] * (m ** 3)) + (koefisien[1] * (m ** 2)) + (koefisien[2] * m) + (koefisien[3])
    G = 25000

    x_nilai = bulan.copy()
    y_nilai = [storageEq(G, P, x) for x in x_nilai]

    jumlahAwal = max(bulan) + 1
    isFound = crossingPoint(x_nilai, y_nilai)

    while isFound == 'NaN':
        x_nilai.append(jumlahAwal)
        y_nilai.append(storageEq(G, P, jumlahAwal))
        isFound = crossingPoint(x_nilai, y_nilai)
        jumlahAwal += 1

    tiPot_x = crossingPoint(x_nilai, y_nilai)
    tiPot_y = storageEq(G, P, tiPot_x)

    print(f"X where Y is near and above Zero: {tiPot_x}")
    print(f"P({tiPot_x}) = {P(tiPot_x):.3f}")
    print(f"{G} - P({tiPot_x}) = {storageEq(G, P, tiPot_x):.3f}")
    print(f"{G} - {P(tiPot_x):.3f} = {storageEq(G, P, tiPot_x):.3f}")
    print(f"{G} - P({tiPot_x + 1}) = {storageEq(G, P, tiPot_x + 1):.3f}")
    print(f"{G} - {P(tiPot_x + 1):.3f} = {storageEq(G, P, tiPot_x + 1):.3f}")
 
    fig, ax = plt.subplots()
    ax.set_xlim(0, tiPot_x + 10)
    ax.set_ylim(-1000, 25000)

    plt.plot(x_nilai, y_nilai, color='teal', label='Original Data Points')
    plt.scatter(tiPot_x, storageEq(G, P, tiPot_x), color='red', label='Crossing Point')
    plt.scatter(tiPot_x + 1, storageEq(G, P, tiPot_x + 1), color='orange', label='Pass the Crossing Point')
    
    plt.xlabel('Month')
    plt.ylabel('Bag Production')
    plt.legend()
    plt.grid(True)

    plt.show()



finalEq()