#include <cstddef>
#include <cmath>

extern "C"
{

struct Point
{
    int x;
    int y;
};

double area(struct Point *p1, struct Point *p2)
{
    return sqrt((p2->x - p1->x) * (p2->y - p1->y));
}

int sum(int* arr, size_t n)
{
    int res = 0;
    for (size_t i = 0; i < n; ++i)
    {
        res += arr[i];
    }
    return res;
}

int fibonacci(int n)
{
    if (n < 2)
        return 1;
    return fibonacci(n-1) + fibonacci(n-2);
}

}
