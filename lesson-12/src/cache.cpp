#include <ctime>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <shared_mutex>
#include <unordered_map>

template<class K, class V>
class ThreadSafeCache
{
public:
    std::optional<V> get(const K& key)
    {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        if (auto it = cache_.find(key); it != cache_.end())
        {
            return std::make_optional(it->second);
        }
        return std::nullopt;
    }

    bool insert(const K& key, const V& value)
    {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        if (auto it = cache_.find(key); it == cache_.end())
        {
            cache_[key] = value;
        }
        return false;
    }

    bool erase(const K& key)
    {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        if (auto it = cache_.find(key); it != cache_.end())
        {
            cache_.erase(key);
            return true;
        }
        return false;
    }
private:
    std::shared_mutex mutex_;
    std::unordered_map<K, V> cache_;
};

ThreadSafeCache<std::string, int64_t> cache;

void execution()
{
    std::srand(std::time({}));
    while(true)
    {
        int random = std::rand() % 100;
        if (random == 1)
        {
            cache.insert("cat", 100500);
        }
        else if (random == 2)
        {
            cache.erase("cat");
        }
        else
        {
            auto res = cache.get("cat");
            if (res)
                std::cout << res.value() << std::endl;
            else
                std::cout << "no value" << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main()
{
    std::vector<std::thread> threads;
    for (size_t i = 0; i < 12; ++i)
    {
        threads.emplace_back(execution);
    }

    for (auto& thread: threads)
    {
        thread.join();
    }
    return 0;
}
