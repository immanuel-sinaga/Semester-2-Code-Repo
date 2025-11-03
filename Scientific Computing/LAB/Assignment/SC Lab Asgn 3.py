# Immanuel Sinaga - 2702286412

# Tuliskan kode dengan baik sesuai dengan perintah yang diberikan. Kumpulkan file python dalam ekstensi py sebagai jawaban.
# Kerjakan tugas no 1 pada textbook Chapter 19 bagian Summary and Problems (hal 333).

# Write a function my_nth_root(x,n,tol) where x and tol are strictly positive scalars, and n is an integer strictly greater than 1.
# The output argument, r, should be an approximation r = sqr(x)^N, the Nth root of x. 
# This approximation should be computed by using the Newton–Raphson method to find the root of the function f(y) = y^N - x. 
# The error metric should be |f(y)|.


def my_nth_root(x, n, tol):
    # Fungsi dan turunan fungsi
    f = lambda y: y**n - x
    df = lambda y: n * y**(n-1)

    # Validasi data (x dan tol skalar positif, n bilangan bulat diatas satu)
    if x <= 0 or tol <= 0 or n <= 1 or not isinstance(n, int):
        print("Error input value is not valid")
        return 'NaN'
    

    # Nilai awal
    r = 1
    
    # Newton-Raphson
    delta = abs(f(r))
    while delta > tol:
        r -= f(r) / df(r)
        delta = abs(f(r))
    
    return r

# root = my_nth_root(27, 3, 1e-6)
# x = 27
# n = 3
# if root != 'NaN':
#     print("Akar ke-%d dari %f adalah"%(n, x), root)
    