#include <mutex>
#include <queue>
#include <vector>
#include <chrono>
#include <thread>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include <condition_variable>

struct Client
{
    size_t id;
    size_t hair_len;
};

std::queue<Client> clients;

class Barber
{
public:
    Barber() = default;
    Barber(size_t max_chairs) : max_chairs_(max_chairs) {}

    void work()
    {
        Client client;
        while(true)
        {
            {
                std::unique_lock<std::mutex> lock(mutex_);
                if (clients.empty())
                {
                    std::cout << "barber is sleeping...\n";
                    busy_.wait(lock);
                    std::cout << "barber wake up...\n";
                }
                client = clients.front();
                clients.pop();
            }
            trim(client);
        }
    }

    void trim(Client& client)
    {
        std::cout << "Barber is triming client #" << client.id << " with " << client.hair_len << " length\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(client.hair_len * 10));
    }

    void push(Client& client)
    {
        std::unique_lock<std::mutex> lock(mutex_);
        if (clients.size() < max_chairs_)
        {
            clients.push(client);
            std::cout << "client #" << client.id << " is waiting for barber\n";
            busy_.notify_one();
        }
        else
        {
            std::cout << "client #" << client.id << " get out\n";
        }
    }

private:
    size_t max_chairs_{0};
    std::mutex mutex_;
    std::condition_variable busy_;
};

int main()
{
    std::srand(std::time(0));
    std::vector<std::thread> threads;
    Barber barber{3};
    threads.emplace_back([](Barber& barber){
        barber.work();
    }, std::ref(barber));

    for (size_t i = 0; i < 12; ++i)
    {
        size_t hair_len = std::rand() % 500;
        Client client(i, hair_len);
        threads.emplace_back([](Client client, Barber& barber){
            std::this_thread::sleep_for(std::chrono::milliseconds(std::rand() % 10000));
            barber.push(client);
        }, client, std::ref(barber));
    }

    for (auto& thread : threads)
    {
        thread.join();
    }
    return 0;
}
