#include <iostream>

class A
{
public:
    A() : data_(new char[1024])
    {
        // Шаг 1 ^
        std::cout << "A()" << std::endl;
        // Шаг 2
        try
        {
            //throw 1;
        } catch (...)
        {
            destroy();
        }
        // Шаг 3
    }

    void destroy()
    {
        delete[] data_;
    }

    ~A()
    {
        std::cout << "~A()" << std::endl;
        throw 1;
        destroy();
    }
private:
    char* data_;
};

int main()
{
    try
    {
        A a;
    }
    catch(int ex)
    {
        std::cout << "catch int" << std::endl;
    }
}
