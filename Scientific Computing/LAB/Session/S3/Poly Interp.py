import numpy as np
import matplotlib.pyplot as plt

x = [0, 1, 2]
y = [1, 3, 2]

# data = [[0, 1], [1, 3], [2, 2]]

# Newton's Polynomial Interpolation

def divided_diff(x, y):
    # Cari nilai a
    n = len(x)
    a = np.zeros([n, n])
    
    for i in range(n):
        a[i][0] = y[i]
    
    for j in range(1, n):
        for i in range(n-j):
            a[i][j] = (a[i+1][j-1] - a[i][j-1]) / (x[i+j] - x[i])
    
    return a[0]

def interpolate_newton(a, x, xs):
    n = len(a)
    ys = a[0]
    for i in range(1, n):
        yi = a[i]
        for j in range(i):
            yi = yi * (xs - x[j])
        ys = ys + yi
    return ys
    
print(interpolate_newton(divided_diff(x, y), x, 0.5))

xd = np.arange(0, 2.1, 0.1)
yd = []
for i in xd:
    yd.append(interpolate_newton(divided_diff(x, y)), x, 0.5)
plt.figure(figsize=(4, 3))
plt.plot(xd, yd)
plt.plot(x, y, 'ob')
plt.plot(0.5, interpolate_newton(divided_diff(x, y), x, 0.5), 'or')
plt.show()