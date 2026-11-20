#include <iostream>
#include <vector>

namespace my
{
template<class T>
class vector
{
public:
    using size_type = size_t;
    using value_type = T;
public:
    vector() = default;
    vector(size_type size): size_(size), capacity_((size_+1)*2), data_(new T[capacity_]) {}

    void push_back(value_type value)
    {
        if (capacity_ == size_)
        {
            capacity_ = (size_+1) * 2;
            value_type *tmp = new T[capacity_];
            std::cout << "Coping vector..." << std::endl;
            for (size_t i = 0; i < size_; ++i)
            {
                tmp[i] = std::move(data_[i]);
            }
            delete[] data_;
            data_ = tmp;
        }
        data_[size_++] = value;
    }

    ~vector()
    {
        delete[] data_;
    }

    size_type size() const noexcept
    {
        return size_;
    }

    size_type capacity() const noexcept
    {
        return capacity_;
    }
private:
    size_type size_{0};
    size_type capacity_{0};
    T* data_{nullptr};
};

} // namespace my

struct Foo
{
    uint32_t age;
    std::string name;
    size_t salary;
    Foo(uint32_t age, std::string name, size_t salary) : age(age), name(name), salary(salary) {}
};

int main()
{
    {
        my::vector<std::string> arr;
        for (size_t i = 0; i < 10; ++i)
        {
            arr.push_back("hello");
            std::cout << arr.size() << ":" << arr.capacity() << std::endl;
            arr.push_back("world");
            std::cout << arr.size() << ":" << arr.capacity() << std::endl;
            arr.push_back("cup");
            std::cout << arr.size() << ":" << arr.capacity() << std::endl;
        }
        // n + n/2 + n/4 + n/8 + ... = n(1+1/2+1/4+1/8+ ...) -> O(2n) -> O(n)
    }
    std::vector<std::vector<int32_t>> matrix{10, std::vector<int32_t>{20, -1}};

    std::vector<Foo> arr2;
    arr2.push_back(Foo{10, "Fluffy", 0});
    arr2.emplace_back(3, "Shlepardy", 0);
    std::vector<int32_t> arr;
    for (size_t i = 0; i < 1000; ++i)
    {
        arr.push_back(100);
    }
    std::cout << arr.size() << ":" << arr.capacity() << std::endl;
    arr.resize(10);
    std::cout << arr.size() << ":" << arr.capacity() << std::endl;
    //arr.clear();
    std::cout << arr.size() << ":" << arr.capacity() << std::endl;
    //arr.shrink_to_fit();
    std::cout << "After shrink to fit\n" << arr.size() << ":" << arr.capacity() << std::endl;
    std::vector<int32_t>().swap(arr);
    std::cout << "After swap\n" << arr.size() << ":" << arr.capacity() << std::endl;
    return 0;
}
