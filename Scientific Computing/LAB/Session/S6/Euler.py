import numpy as np

# Fungsi Diferensiasi
f = lambda x, y: (x**2) - (4 * y)
y0 = 1
h = 0.01
xt = 0.03

# Euler biasa
def euler (f, xt, y0, h):
    x = np.arange(0, xt, h)
    for x0 in x:
        y0 += h * f(x0, y0)
    return y0

# Runge Kutta
def rk_2(f, xt, y0, h, mode = 'mod_euler'):
    if mode == 'mod_euler':
        c0 = 0
        c1 = 1
        p = 0.5
        q = 0.5
    elif mode == 'heun':
        c0 = 0.5
        c1 = 0.5
        p = 1
        q = 1
    elif mode == 'ralston':
        c0 = 1 / 3
        c1 = 2 / 3
        p = 3 / 4
        q = 3 / 4

    x = np.arange(0, xt, h)
    for x0 in x:
        k0 = c0 * h * f(x0, y0)
        k1 = c1 * h * f(x0 + (p * h), y0 + (q * h * f(x0, y0)))
        y0 += k0 + k1 
    return y0

result = euler(f, xt, y0, h)
print("Euler: ", result)
result = rk_2(f, xt, y0, h)
print("Runge Kutta Mod Euler: ", result)
result = rk_2(f, xt, y0, h, 'heun')
print("Runge Kutta Heun: ", result)
result = rk_2(f, xt, y0, h, 'ralston')
print("Runge Kutta Ralston: ", result)