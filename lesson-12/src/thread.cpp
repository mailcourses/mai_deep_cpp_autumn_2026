#include <thread>
#include <vector>
#include <chrono>
#include <iostream>

void execution(size_t external_id, std::string& id_str)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(external_id * 100));
    std::cout << external_id << ":" << id_str << std::endl;
    id_str.push_back('#');
}

int main()
{
    const size_t thread_n = std::thread::hardware_concurrency();
    std::cout << "Max threads count: " << thread_n << std::endl;

    std::vector<std::thread> threads;
    std::vector<std::string> id_strs(thread_n);
    for (size_t i = 0; i < thread_n; ++i)
    {
        id_strs[i] = std::to_string(i);
        threads.emplace_back( execution, i, std::ref(id_strs[i]) );
    }

    for (auto &thread : threads)
    {
        thread.join(); // detach()
    }

    for (auto& str : id_strs)
    {
        std::cout << "id: " << str << std::endl;
    }


    return 0;
}

