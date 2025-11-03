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

def cubic_poly_calc(koefisien, x):

    return koefisien[0] * x**3 + koefisien[1] * x**2 + koefisien[2] * x + koefisien[3]



bulan, nilai = read_csv('aol_data.csv')

koefisien = cubic_LSR(bulan, nilai)

x_nilai = bulan
y_nilai = [cubic_poly_calc(koefisien, x) for x in x_nilai]

print(f"P(m) = {koefisien[0]}m^3 + {koefisien[1]}m^2 + {koefisien[2]}m + {koefisien[3]}")

bulanUser = int(input("Please input your data (month): "))
produksiUser = cubic_poly_calc(koefisien, bulanUser)
print(f"{produksiUser:.3f} = {koefisien[0]}({bulanUser})^3 + {koefisien[1]}({bulanUser})^2 + {koefisien[2]}({bulanUser}) + {koefisien[3]}")

plt.scatter(bulan, nilai, color='teal', label='Original Data Points')
plt.scatter(bulanUser, produksiUser, color='red', label='User Input')

plt.xlabel('Month')
plt.ylabel('Bag Production')
plt.legend()
plt.grid(True)

plt.show()