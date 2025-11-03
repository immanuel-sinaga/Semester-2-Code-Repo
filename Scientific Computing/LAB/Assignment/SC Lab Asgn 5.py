# Immanuel Sinaga - 2702286412

# Kumpulkan file py jawaban sesuai yang diminta
# Kerjakan soal no 4 dari bagian Summary and Problems Chapter 21 di textbook (hal 365).

import numpy as np

def riemann(f, a, b, n, mode = 'right'):
    h = (b - a) / n
    X = []
    result = 0
    if mode == 'left':
        X = np.arange(a, b, h)
    elif mode == 'right':
        X = np.arange(a+h, b+h, h)
    elif mode == 'mid':
        xt = np.arange(a, b+h, h)
        for i in range(len(xt) - 1):
            mid = (xt[i] + xt[i+1]) / 2
            X.append(mid)
    for x in X:
        result += h * f(x)
        
    return result

def simpson(f, a, b, n):
    h = (b - a) / n
    x = np.arange(a, b+h, h)
    r38 = 0
    r13 = 0
    m = 0

    if (n % 2) != 0:
        r38 = ((3 * h) / 8) * (f(x[0]) + (3 * f(x[1])) + (3 * f(x[2])) + f(x[3]))
        m = 3

    odd = 0
    for i in range(m+1, len(x)-1, 2):
        odd += 4 * f(x[i])
    even = 0
    for i in range(n+2, len(x)-2, 2):
        even += 2 *f(x[i])
    r13 = (h / 3) * (f(x[m]) + odd + even + f(x[-1]))

    result = r38 + r13

    return result

def trapezoid(f, a, b, n):
    h = (b - a) / n
    sum = f(a) + f(b)
    for i in range(1, n):
        k = (i * h) + a
        sum += (2 * f(k))
    sum = (sum * h) / 2

    return sum

def my_num_calc(f, a, b, n, option):
    if option == 'rect':
        I = riemann(f, a, b, n)
    elif option == 'trap':
        I = trapezoid(f, a, b, n)
    elif option == 'simp':
        I = simpson(f, a, b, n)
    else:
        I = 'NaN'
    return I

f = lambda x : x ** 2
print("Riemann right :", my_num_calc(f, 0, 5, 5, 'rect'))
print("Trapezoid : ", my_num_calc(f, 0, 5, 5, 'trap'))
print("Simpson Rule : ", my_num_calc(f, 0, 5, 5, 'simp'))