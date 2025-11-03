import numpy as np

def is_dominant(A):
        isDominant = True
        diag = []
        ndiag = []

        for i in range(len(A)):
                diag.append(abs(A[i][i]))

        for i in range(len(A)):
                nsum = 0
                for k in range(len(A[i]) - 1):
                        nsum += abs(A[i][k])
                nsum -= diag[i]
                ndiag.append(nsum)

        for i in range(len(diag)):
                if diag[i]<= ndiag[i]:
                        isDominant = False

        return isDominant

def gauss_seidel(x, eps):
        x_old = np.array(x)
        erd = 999
        while erd > eps:
                x[0] = (14 - (3 * x_old[1]) + (3 * x_old[2])) / 8
                x[1] = (-5 - (2 * x_old[0]) + (5 * x_old[2])) / 8
                x[2] = (-8 - (3 * x_old[0]) - (5 * x_old[1])) / 10
                x_new = np.array([x[0], x[1], x[2]])
                erd = np.sqrt(np.dot(x_new - x_old, x_new - x_old))
                x_old = x_new
        return x

aug = np.array([[8, 3, -3, 14],
               [-2, -8, 5, 5],
               [3, 5, 10, -8]], dtype = float)

def forward_elim(A):
        for i in range(len(A) - 1):
                a = A[i][i]
                for k in range(len(A[i])):
                        A[i][k] /= a
                        a = A[i][i]
                for j in range(i + 1, len(A)):
                        lb = A[j][i] / a
                        for k in range(len(A[i])):
                                A[j][k] -= (lb * A[i][k])
        return A

def back_elim(A):
        for i in range(len(A) - 1, 0, -1):
                a = A[i][i]
                for k in range(len(A[i])):
                        A[i][k] /= a
                        a = A[i][i]
                for j in range(i - 1, -1, -1):
                        lb = A[j][i] / a
                        for k in range(len(A[i])):
                                A[j][k] -= (lb * A[i][k])
        return A   

A = forward_elim(aug)
print(A)
B = back_elim(A)
print(B)