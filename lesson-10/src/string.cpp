#include <iostream>

namespace my
{

class string
{
public:
    string(size_t n) : capacity_(n)
    {
        if (!is_sso())
        {
            heap_data.data_ = new char[capacity_];
        }
    }

    string(const char* data) : capacity_(strlen(data))
    {
        if (is_sso())
        {
            std::cout << "SSO used!" << std::endl;
            std::memcpy(buffer, data, capacity_);
        }
        else {
            std::cout << "Heap used!" << std::endl;
            heap_data.data_ = new char[capacity_];
            for (size_t i = 0; i < capacity_; ++i)
            {
                heap_data.data_[i] = data[i];
            }
        }
    }

    string(const string& rhs)
    {
        if (is_sso())
        {
            std::memcpy(this, &rhs, sizeof(rhs));
        }
        else
        {
            heap_data.data_ = new char[rhs.capacity_];
            for (size_t i = 0; i < rhs.heap_data.size_; ++i)
            {
                heap_data.data_[i] = rhs.heap_data.data_[i];
            }
        }
    }

private:
    size_t capacity_;

    union {
        struct {
            size_t size_;
            char* data_;
        } heap_data;

        char buffer[sizeof(heap_data)];
    };

    bool is_sso() const
    {
        return capacity_ < sizeof(heap_data);
    }
};

} // namespace my

int main()
{
    my::string s1{"Hello, world"};
    my::string s2{"Helloooooooooooooooooooooooo, world"};
}
