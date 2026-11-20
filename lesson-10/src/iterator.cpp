#include <iostream>
#include <iterator>
#include <numeric>
#include <set>

namespace my
{

template<class T>
class ArrayIterator : public std::iterator<std::forward_iterator_tag, T>
{
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using pointer = T*;
    using reference = T&;

    ArrayIterator(T* ptr) : ptr_(ptr) {}
    ArrayIterator& operator++()
    {
        ptr_ += 1;
        return *this;
    }

    bool operator==(const ArrayIterator& rhs) const
    {
        return ptr_ == rhs.ptr_;
    }

    T& operator*() const
    {
        return *ptr_;
    }

private:
    T* ptr_{nullptr};
};

template<class T, size_t n>
class array
{
public:
    array(std::initializer_list<T> lst)
    {
        for (auto begin = lst.begin(); begin != lst.end(); ++begin)
        {
            data_[size_++] = *begin;
        }
    }

    ArrayIterator<T> begin()
    {
        return ArrayIterator<T>(data_);
    }

    ArrayIterator<T> end()
    {
        return ArrayIterator<T>(data_ + size_);
    }
private:
    size_t size_{0};
    T data_[n];
};

} // namespace my

int main()
{
    my::array<int32_t, 5> arr = {1, 5, 3, 2, 6};
    for (auto it : arr)
    {
        std::cout << it << std::endl;
    }

    {
        std::vector<int32_t> vec = {1, 5, 3, 2, 6};
        int32_t sum = std::accumulate(std::begin(vec), std::end(vec), 0);
        std::sort(std::begin(vec), std::end(vec));
        std::cout << "sum: " << sum << std::endl;
    }
    {
        int32_t sum = std::accumulate(std::begin(arr), std::end(arr), 0);
        std::cout << "sum: " << sum << std::endl;
        //std::sort(std::begin(arr), std::end(arr));
    }
    {
        std::set<int32_t> set = {1, 5, 3, 2, 6};
        int32_t sum = std::accumulate(std::begin(set), std::end(set), 0);
        std::cout << "sum: " << sum << std::endl;
    }
}
