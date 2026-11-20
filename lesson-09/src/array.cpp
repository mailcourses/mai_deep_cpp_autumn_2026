#include <iostream>
#include <array>

int main()
{
    std::array<int, 0> arr1;
    std::array<int, 3> arr2 = {1, 2, 3};
    std::cout << std::boolalpha << arr1.empty() << " vs. " << arr2.empty() << std::endl;

    std::cout << arr2[4] << std::endl;
    std::cout << arr2.at(4) << std::endl;
}
