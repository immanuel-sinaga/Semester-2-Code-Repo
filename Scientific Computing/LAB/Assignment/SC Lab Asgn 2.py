# Immanuel Sinaga - 2702286412

# Jawaban harus berupa kode fungsi saja tanpa ada kode untuk mencoba fungsi tersebut.
# Kerjakan soal no 2 dari text book Chapter 17 bagian Problems. 
# Sesuai dengan petunjuk, Anda dilarang menggunakan fungsi bawaan library Numpy atau Scikit untuk menjawab hal ini.

# Write a function my_cubic_spline(x, y, X) where x and y are arrays that contain experimental data points, and X is an array. 
# Assume that x and X are in ascending order and have unique elements. 
# The output argument, Y, should be an array the same size as X, where Y[i] is cubic spline interpolation of X[i]. 
# Do not use interp1d or CubicSpline.

def cari_indeks(x, X):
    index = -1
    for i in range(len(x) - 1):
        if X >= x[i] and X <= x[i + 1]:
            index = i
            break
    return index

def sle_knot(A):
    for i in range(len(A) - 1):
        a = A[i][i]
        for k in range(len(A[i])):
            A[i][k] /= a
        a = A[i][i]
        for j in range(i + 1, len(A)):
            lb = A[j][i] / a
            for k in range(len(A[i])):
                A[j][k] -= (lb * A[i][k])
    for i in range(len(A) - 1, 0, -1):
        a = A[i][i]
        for k in range(len(A[i])):
            A[i][k] /= a
        a = A[i][i]
        for j in range(i - 1, -1, -1):
            lb = A[j][i] / a
            for k in range(len(A[i])):
                A[j][k] -= (lb * A[i][k])
    k = [row[-1] for row in A]
    k.insert(0, 0)
    k.append(0)
    return k

def persamaan_knot(x, y):
    n = len(x) - 2
    A = [[0] * (n + 1) for i in range(n)]
    for i in range(n):
        j = i + 1
        h1 = x[j] - x[j - 1]
        h2 = x[j + 1] - x[j]
        A[i][i] = 2 * (h1 + h2)
        A[i][-1] = 6 * (((y[j - 1] - y[j]) / h1) - ((y[j] - y[j + 1]) / h2))
        if i != 0:
            A[i][i - 1] = h1
        if i != n - 1:
            A[i][i + 1] = h2
    return A

def my_cubic_spline(x, y, X):
    k = sle_knot(persamaan_knot(x, y))
    Y = []
    for i in X:
        j = cari_indeks(x, i)
        if j != -1:
            h = x[j + 1] - x[j]
            a = (k[j + 1] - k[j]) / (6 * h)
            b = k[j] / 2
            c = (y[j + 1] - y[j]) / h - (2 * h * k[j] + h * k[j + 1]) / 6
            d = y[j]
            y_int = a * (i - x[j]) ** 3 + b * (i - x[j]) ** 2 + c * (i - x[j]) + d
            Y.append(y_int)
        else:
            Y.append('Out of range')
    return Y