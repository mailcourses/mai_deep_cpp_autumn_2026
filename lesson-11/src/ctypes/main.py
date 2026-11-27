#! /usr/bin/env python3

import ctypes

LIBC_PATH = '/usr/lib64/libc.so.6'

def main():
    libc = ctypes.CDLL(LIBC_PATH)
    libc.strstr.argstype = [ctypes.c_char_p, ctypes.c_char_p]
    libc.strstr.restype = ctypes.c_char_p

    res = libc.strstr(b'banana', b'ana')

    ulib = ctypes.CDLL('/home/poisk/mai_deep_cpp_autumn_2026/lesson-11/src/ctypes/libutils.so')
    ulib.sum.artstype = [ctypes.POINTER(ctypes.c_int), ctypes.c_int]
    ulib.sum.restype = ctypes.c_int
    arr = [1, 9, 4, 3]
    arr_type = ctypes.c_int * len(arr)
    res = ulib.sum(arr_type(*arr), len(arr))
    print(res)

if __name__ == "__main__":
    main()
