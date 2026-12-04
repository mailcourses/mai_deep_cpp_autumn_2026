#include <future>
#include <iostream>

int execution()
{
    std::this_thread::sleep_for(std::chrono::seconds(5));
    return 42;
}

int main()
{
    auto f = std::async(std::launch::async, execution);

    while (true)
    {
        auto status = f.wait_for(std::chrono::seconds(1));
        if (status == std::future_status::deferred)
        {
            std::cout << "задача еще не стартовала" << std::endl;
            [[maybe_unused]]auto res = f.get();
            break;
        }
        else if (status == std::future_status::timeout)
        {
            std::cout << "результата не дождались" << std::endl;
        }
        else if (status == std::future_status::ready)
        {
            std::cout << "все готово" << std::endl;
            break;
        }
    }
    return 0;
}
