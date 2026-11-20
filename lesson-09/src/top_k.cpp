#include <iostream>
#include <vector>
#include <queue>

const uint32_t K = 5;

int main()
{
    {
        std::vector<int32_t> arr = {4, 9, 1, 2, 3, 8, 0, 6, 5};
        // O(nlog n)
        std::sort(arr.begin(), arr.end());
        // O(n)
        std::reverse(arr.begin(), arr.end());
        for (size_t i = 0; i < K; ++i)
        {
            std::cout << arr[i] << std::endl;
        }
        // O(nlog n + n) -> O(nlogn)
    }
    std::cout << "===============" << std::endl;
    {
        std::vector<int32_t> arr = {4, 9, 1, 2, 3, 8, 0, 6, 5};
        std::priority_queue<int32_t, std::vector<int32_t>, std::greater<int32_t>> pq;
        // O(n)
        for (int32_t num : arr)
        {
            // O(log(k))
            pq.push(num);
            if (pq.size() > K)
            {
                // O(logk)
                pq.pop();
            }
        }
        // O(nlogk)
        //std::vector<int32_t> res(K, 0); // size == 5, capacity == 5
        std::vector<int32_t> res; res.reserve(K); // size == 0, capacity == 5
        // O(k)
        for (size_t i = 0; i < K; ++i)
        {
            // O(logk)
            res.push_back( pq.top() );
            pq.pop();
        }
        // O(k)
        std::reverse(std::begin(res), std::end(res));
        // O(k)
        for (size_t i = 0; i < K; ++i)
        {
            std::cout << res[i] << std::endl;
        }
        // O(nlogk + klogk + k + k) -> O(nlogk)
    }
    return 0;
}
