
#include <iostream>

// int max(int x, int y)
// {
//     return (x < y) ? y : x;
// }

template <typename T>
T max(T x, T y)
{
    return (x < y) ? y : x;
}

int main()
{
    std::cout << max<int>(1, 2) << '\n';       // instantiates and calls function max<int>(int, int)
    std::cout << max<>(1, 2) << '\n';          // instantiates and calls function max<int>(int, int)
    std::cout << max(1, 2) << '\n';            // calls max<int>(int, int)
    std::cout << max<>(1.3, 2.5) << '\n';      // calls max<double>(double, double)
    std::cout << max(1.0, 2.0) << '\n';        // calls max<double>(double, double)
    std::cout << max('a', 'b') << '\n';        // calls max<char>(char, char)
    std::cout << max(1.0f, 2.0f) << '\n';      // calls max<float>(float, float)
    std::cout << max<double>(1, 3) << '\n';    // calls max<float>(float, float)
    std::cout << max<int>(1.0f, 2.0f) << '\n'; // calls max<float>(float, float)
    // std::cout << max(1, 2.0f) << '\n';    // calls max<float>(float, float)
    // std::cout << max(1, 2.0) << '\n';     // calls max<float>(float, float)
    return 0;
}