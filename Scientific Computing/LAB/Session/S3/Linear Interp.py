import numpy as np
import matplotlib.pyplot as plt

x = [0, 1, 2]
y = [1, 3, 2]

# data = [[0, 1], [1, 3], [2, 2]]

# Linear Interpolation

def search_index(x, xs):
    # Cari indeks data yang mengapit
    idx = -1
    
    for i in range(len(x)):
        if (x[i] <= xs) and (x[i+1] >= xs):
            idx = i
            break
    
    return idx

def interpolate_linear(x, y, xs):
    i = search_index(x, xs)
    if i != -1:
        ys = y[i] + (((y[i+1] - y[i]) / (x[i+1] - x[i])) * (xs - x[i]))
        return ys
    else:
        return 'NaN'
    
def print_ys():
    if ys != 'NaN':
        print(ys)
    else:
        print("Out of range")

def pltshow():   
    plt.figure(figsize = (4, 3))
    plt.plot(x, y)
    plt.plot(x, y, 'ob')
    plt.plot(xs, ys, 'or')
    plt.show()

xs = 0.5
ys = interpolate_linear(x, y, xs)

print_ys()
pltshow()