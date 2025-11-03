import matplotlib.pyplot as plt
import numpy as np
import math

f = lambda x: (x ** 2) - 2
df = lambda x: 2 * x

def newtonraphson(f, df, x0 , eps):
    delta = abs(f(x0))
    while delta > eps:
        x0 -=f(x0) / df(x0)
        delta = abs(f(x0))
    return x0

def newtonraphson_graph(f, df, x0 , eps):
    x = [x0]
    y = [f(x0)]
    delta = abs(f(x0))
    while delta > eps:
        x0 -=f(x0) / df(x0)
        delta = abs(f(x0))
        x.append(x0)
        y.append(f(x0))
    return x0, x, y

x0 = 2
eps = 1e-4
root = newtonraphson(f, df, x0, eps)
real_root = math.sqrt(2)
err = abs(real_root - root)
print('Approximation: ', root)
print('Real: ', real_root)
print('Error: ', err)

root, x, y = newtonraphson_graph(f, df, x0, eps)

plt.figure(figsize = (4, 3))
plt.plot(xd, yd)
plt.plot(x, y, 'ob')
plt.plot(root, f(root), 'or')
plt.grid()
plt.show()

