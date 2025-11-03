import numpy as np

g = 9.8
l = 0.3

f = np.array([[0, 1], [(-g / l), 0]])
y0 = np.array ([0.01, 0])

xt = 0.05
h = 0.01

def euler_red (f, xt, y0, h):
    n = len(y0)
    I = np.identity(n)
    x = np.arange(0, xt, h)
    for x0 in x:
        y0 = np.dot(I, y0) + (h * np.dot(f, y0))
    return y0

result = euler_red(f, xt, y0, h)
print("Euler Red: ", result)