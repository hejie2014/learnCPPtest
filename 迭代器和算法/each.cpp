#include <algorithm>
#include <array>
#include <iostream>

void doubleNumber(int &i)
{
    i *= 2;
}

int main()
{
    std::array arr{1, 2, 3, 4};

    std::for_each(arr.begin(), arr.end(), doubleNumber);

    for (int i : arr)
    {
        std::cout << i << ' ';
    }

    std::cout << '\n';

    return 0;
}

std::ranges::for_each(arr, doubleNumber); // Since C++20, we don't have to use begin() and end().
// std::for_each(arr.begin(), arr.end(), doubleNumber); // Before C++20

for (auto &i : arr)
{
    doubleNumber(i);
}
std::for_each(std::next(arr.begin()), arr.end(), doubleNumber);
// Now arr is [1, 4, 6, 8]. The first element wasn't doubled.