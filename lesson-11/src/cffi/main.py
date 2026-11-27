#! /usr/bin/env python3

import cffi

def main():
    ffi = cffi.FFI()
    lib = ffi.dlopen('/home/poisk/mai_deep_cpp_autumn_2026/lesson-11/src/ctypes/libutils.so')
    ffi.cdef('''int sum(int*, size_t);
    struct Point {
        int x;
        int y;
    };
    double area(struct Point *p1, struct Point *p2);''')
    arr = [1, 5, 6, 3, 10]
    c_arr = ffi.new('int[]', arr)
    res = lib.sum(c_arr, len(arr))

    point1 = ffi.new('struct Point*')
    point2 = ffi.new('struct Point*')
    point1.x = 10
    point1.y = 20
    point2.x = 5
    point2.y = 3
    area = lib.area(point1, point2)
    print(res, area)

if __name__ == "__main__":
    main()
