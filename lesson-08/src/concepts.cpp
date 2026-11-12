#include <iostream>

struct A
{
    int cached() const
    {
        return 10000;
    }
};

struct B
{
    double cached() const
    {
        return 10000.9;
    }
};

struct C
{
    int x;
};

// Концепт, проверяющий, что существует у типа
// функция int cached() const
template<class T>
concept HasCachedFunc = requires(T t) {
    //{ t.cached() } -> std::convertible_to<int>;
    { t.cached() } -> std::same_as<int>;
};

template<HasCachedFunc T>
int calculate(const T& t)
{
    std::cout << "fast calculate" << std::endl;
    return t.cached();
}

template<class T>
int calculate(const T& t)
{
    int res = 0;
    std::cout << "looooooong calculate" << std::endl;
    // Долгие вычисления res
    return res;
}

int main()
{
    {
        A a;
        calculate(a);
    }
    {
        B b;
        calculate(b);
    }
    {
        C c;
        calculate(c);
    }
}


