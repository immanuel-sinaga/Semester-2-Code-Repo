import matplotlib.pyplot as plt
import numpy as np
import math

f = lambda x: (x ** 2) - 2

def bisection(f, a, b, eps):
    if (f(a) * f(b)) < 0:
        delta = abs(a - b)
        m = 'NaN'
        while delta > eps:
            m = (a + b) / 2
            if (f(a) * f(m)) < 0:
                b = m
            elif (f(m) * f(b)) < 0:
                a = m
            elif f(m) == 0:
                return m
            delta = abs(a - b)
        return m
    elif (f(a) * f(b)) == 0:
        if f(a) == 0:
            return a
        elif f(b) == 0:
            return a
    else :
        return 'NaN'
    
def bisection_graph(f, a, b, eps):
    x = [a, b]
    y = [f(a), f(b)]

    if (f(a) * f(b)) < 0:
        delta = abs(a - b)
        m = 'NaN'
        while delta > eps:
            m = (a + b) / 2
            if (f(a) * f(m)) < 0:
                b = m
            elif (f(m) * f(b)) < 0:
                a = m
            elif f(m) == 0:
                return m, x, y
            x.append(m)
            y.append(f(m))
            delta = abs(a - b)
        return m, x, y
    elif (f(a) * f(b)) == 0:
        if f(a) == 0:
            return a, x, y
        elif f(b) == 0:
            return b, x, y
    else :
        return 'NaN', x, y

a = 0
b = 2
eps = 1e-4
root = bisection(f, a, b, eps)
if root != 'NaN':
    real_root = math.sqrt(2)
    err = abs(real_root - root)
    print('Approximation: ', root)
    print('Real: ', real_root)
    print('Error: ', err)
else:
    print("No root is found in the interval")

root, x, y = bisection_graph(f, a, b, eps)

xd = np.arange(a, b+0.1, 0.1)
yd = []

for i in xd:
    yd.append(f(i))

plt.figure(figsize = (4, 3))
plt.plot(xd, yd)
plt.plot(x, y, 'ob')
if root != 'NaN':
    plt.plot(root, f(root), 'or')
plt.grid()
plt.show()
