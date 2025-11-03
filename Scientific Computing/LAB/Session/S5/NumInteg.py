import numpy as np

# Riemann Integration

def riemann (f, a, b, n, mode = 'left'):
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

# f = lambda x: x ** 2
# a = 0
# b = 5
# n = 5

# result = simpson(f, a, b, n)

# print('Approximation: ', result)


# left = riemann (f, a, b, n)
# right = riemann (f, a, b, n, 'right')
# mid = riemann (f, a, b, n, 'mid')

# print('Approximation Left: ', left)
# print('Approximation Right : ', right)
# print('Approximation Middle : ', mid)


