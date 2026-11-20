#include <unordered_map>
#include <iostream>
#include <vector>

int main()
{
    std::unordered_map<std::string, std::vector<int32_t>> groups;
    std::vector<std::string> order;
    const std::vector<std::pair<std::string, size_t>> serp = { {"1", 1}, {"2", 2}, {"1", 3}, {"3", 4}, {"1", 5}};
    for (auto [group, docId] : serp)
    {
        // operator[] <-- non const
        /*if (groups[group].empty())
        {
            //...
        }*/
        if(auto it = groups.find(group); it == groups.end())
        {
            order.push_back(group);
        }
        groups[group].push_back(docId);
    }
    for (auto group : order)
    {
        for (auto docId : groups[group])
        {
            std::cout << group << ":" << docId << std::endl;
        }
    }
}
