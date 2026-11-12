struct A
{
    A() {}
    ~A() {}
};

void bar() noexcept
{
    A a;
}

void foo()
{
    A a;
    bar();
}

int main()
{
    foo();
}
