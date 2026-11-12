#include <iostream>

template<typename T>
void foo(T&& param)
{
}

template <class T>
void print(T&& val)
{
    std::cout << val << '\n';
}

template <class T, class... Args>
void print(T&& val, Args&&... args)
{
    std::cout << val << '\n';
    print(std::forward<Args>(args)...);
    //print(args...);
}

int main()
{
    int w = 100500;
    foo(w);
    foo(std::move(w));

    print(1, 'c', w);
}
