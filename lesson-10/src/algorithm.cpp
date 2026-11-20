#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
    std::vector<int> v { 0, 2, 3, 25, 5 };
    std::vector<int> t { 3, 19, 10, 123 };
    auto result = std::find_first_of(v.begin(), v.end(), t.begin(), t.end());
    if (result == v.end()) {
        std::cout << "no matches found\n";
    } else {
        std::cout << "found a match at "
        << std::distance(v.begin(), result) << "\n";
    }
    return 0;
}
