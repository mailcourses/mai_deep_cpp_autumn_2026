#! /usr/bin/env python3

import time
import ctypes

import cffi

import cutils
import cyutils

MAX_N = 40

def fibonacci(n: int):
    if (n < 2):
        return 1
    return fibonacci(n-1) + fibonacci(n-2)

def py_fibonacci():
    start_ts = time.time()
    res = fibonacci(MAX_N)
    end_ts = time.time()
    print(f"[py] Time of execution is {end_ts - start_ts:.3}s")
    return res

def ctypes_fibonacci():
    ulib = ctypes.CDLL('/Users/a.kukhtichev/sandbox/courses/mai_deep_cpp_autumn_2026/lesson-11/src/ctypes/libutils.so')
    ulib.fibonacci.artstype = [ctypes.c_int]
    ulib.fibonacci.restype = ctypes.c_int
    start_ts = time.time()
    res = ulib.fibonacci(MAX_N)
    end_ts = time.time()
    print(f"[ctypes] Time of execution is {end_ts - start_ts:.3}s")
    return res

def cffi_fibonacci():
    ffi = cffi.FFI()
    lib = ffi.dlopen('/Users/a.kukhtichev/sandbox/courses/mai_deep_cpp_autumn_2026/lesson-11/src/ctypes/libutils.so')
    ffi.cdef('''int fibonacci(int);''')
    start_ts = time.time()
    res = lib.fibonacci(MAX_N)
    end_ts = time.time()
    print(f"[cffi] Time of execution is {end_ts - start_ts:.3}s")
    return res

def cutils_fibonacci():
    start_ts = time.time()
    res = cutils.fibonacci(MAX_N)
    end_ts = time.time()
    print(f"[cutils] Time of execution is {end_ts - start_ts:.3}s")
    return res

def cyutils_fibonacci():
    start_ts = time.time()
    res = cyutils.fibonacci(MAX_N)
    end_ts = time.time()
    print(f"[cyutils] Time of execution is {end_ts - start_ts:.3}s")
    return res

def main():
    py_res = py_fibonacci()
    ctypes_res = ctypes_fibonacci()
    cffi_res = cffi_fibonacci()
    cutils_res = cutils_fibonacci()
    cyutils_res = cyutils_fibonacci()
    assert py_res == ctypes_res == cffi_res == cyutils_res

if __name__ == "__main__":
    main()
