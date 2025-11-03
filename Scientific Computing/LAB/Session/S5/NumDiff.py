import math

# First Forward

def derivate(f, x, h, mode = 'first'):
    result = -1
    if mode == 'first':
        result = (f(x+h) - f(x)) / h
    elif mode == 'second':
        result = (f(x) - (2 * f(x+h)) + f(x+(2*h))) / (h ** 2)
    elif mode == 'third':
        result = (-f(x) + (3 * f(x+h)) - (3 * f(x+(2*h))) + f(x+(3*h))) / (h ** 3)
    elif mode == 'fourth':
        result = (f(x) - (4 * f(x+h)) + (6 * f(x+(2*h))) - (4 * f(x+(3*h))) + f(x+(4*h))) / (h ** 4)
    return result

f = lambda x: math.sin(x)
x0 = math.pi
h = 1e-3

real = math.cos(x0)
result = derivate(f, x0, h)
abs_err = abs(real - result)

print('Approximation: ', result)
print('Real: ', real)
print('Absolute Error: ', abs_err)
