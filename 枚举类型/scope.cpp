#include <iostream>
#include <utility> // for std::to_underlying() (C++23)

int main()
{
    enum class Color
    {
        red,
        blue,
    };

    Color color{Color::blue};

    //   std::cout << color << '\n';                     // won't work, because there's no implicit conversion to int
    std::cout << static_cast<int>(color) << '\n';   // explicit conversion to int, will print 1
    std::cout << std::to_underlying(color) << '\n'; // convert to underlying type, will print 1 (C++23)

    return 0;
}
/*
scope.cpp: In function 'int main()':
scope.cpp:16:23: error: 'to_underlying' is not a member of 'std'
   16 |     std::cout << std::to_underlying(color) << '\n'; // convert to underlying type, will print 1 (C++23)
      |                       ^~~~~~~~~~~~~
scope.cpp:16:23: note: 'std::to_underlying' is only available from C++23 onwards
*/

#include <iostream>
#include <type_traits> // for std::underlying_type_t

enum class Animals
{
    chicken,  // 0
    dog,      // 1
    cat,      // 2
    elephant, // 3
    duck,     // 4
    snake,    // 5

    maxAnimals,
};

// Overload the unary + operator to convert an enum to the underlying type
// adapted from https://stackoverflow.com/a/42198760, thanks to Pixelchemist for the idea
// In C++23, you can #include <utility> and return std::to_underlying(a) instead
template <typename T>
constexpr auto operator+(T a) noexcept
{
    return static_cast<std::underlying_type_t<T>>(a);
}

int main()
{
    std::cout << +Animals::elephant << '\n'; // convert Animals::elephant to an integer using unary operator+

    return 0;
}