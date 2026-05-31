#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

struct Car
{
    std::string_view make{};
    std::string_view model{};
};

int main()
{
    std::array<Car, 3> cars{{{"Volkswagen", "Golf"},
                             {"Toyota", "Corolla"},
                             {"Honda", "Civic"}}};

    int comparisons{0};

    std::sort(cars.begin(), cars.end(),
              // Capture @comparisons by reference.
              [&comparisons](const auto &a, const auto &b)
              {
                  // We captured comparisons by reference. We can modify it without "mutable".
                  ++comparisons;
                  std::cout << a.make << ' ' << b.make << '\n';
                  std::cout << "comparisons: " << comparisons << '\n';
                  // Sort the cars by their make.
                  return a.make < b.make;
                  /*
                  Toyota Volkswagen
                    comparisons: 1
                    Honda Toyota
                    comparisons: 2
                  */
              });

    std::cout << "Comparisons: " << comparisons << '\n';

    for (const auto &car : cars)
    {
        std::cout << car.make << ' ' << car.model << '\n';
    }

    return 0;
}

/*
A default capture (also called a capture-default) captures all variables that are mentioned in the lambda. Variables not mentioned in the lambda are not captured if a default capture is used.
默认捕获（也称为捕获默认值）会捕获 lambda 中提及的所有变量。如果使用了默认捕获，则未在 lambda 中提及的变量不会被捕获。

To capture all used variables by value, use a capture value of =.
要按值捕获所有使用的变量，请使用捕获值 = 。
To capture all used variables by reference, use a capture value of &.
要按引用捕获所有使用的变量，请使用捕获值 & 。

*/

#include <algorithm>
#include <array>
#include <iostream>

int main()
{
    std::array areas{100, 25, 121, 40, 56};

    int width{};
    int height{};

    std::cout << "Enter width and height: ";
    std::cin >> width >> height;

    auto found{std::find_if(areas.begin(), areas.end(),
                            [=](int knownArea) {                    // will default capture width and height by value
                                return width * height == knownArea; // because they're mentioned here
                            })};

    if (found == areas.end())
    {
        std::cout << "I don't know this area :(\n";
    }
    else
    {
        std::cout << "Area found :)\n";
    }

    return 0;
}

//
int health{33};
int armor{100};
std::vector<CEnemy> enemies{};

// 捕获 health 和 armor 通过值，以及 enemies 通过引用。
[health, armor, &enemies]() {};

// 捕获 enemies 通过引用，以及所有其他通过值。
[=, &enemies]() {};

// 捕获 armor 通过值，以及所有其他通过引用。
[&, armor]() {};

// 不合法，我们已经说明我们想要通过引用捕获所有内容。
[&, &armor]() {};

// 不合法，我们已经说明我们想要通过值捕获所有内容。
[=, armor]() {};

// 不合法，armor 出现了两次。
[armor, &health, &armor]() {};

// 不合法，默认捕获必须是捕获组中的第一个元素。
[armor, &]() {};

// Capture health and armor by value, and enemies by reference.
[health, armor, &enemies]() {};

// Capture enemies by reference and everything else by value.
[=, &enemies]() {};

// Capture armor by value and everything else by reference.
[&, armor]() {};

// Illegal, we already said we want to capture everything by reference.
[&, &armor]() {};

// Illegal, we already said we want to capture everything by value.
[=, armor]() {};

// Illegal, armor appears twice.
[armor, &health, &armor]() {};

// Illegal, the default capture has to be the first element in the capture group.
[armor, &]() {};

// userArea 仅在 lambda 定义时计算一次。计算出的面积存储在 lambda 对象中，每次调用时都相同。如果 lambda 是可变的，并且修改了捕获中定义的变量，原始值将被覆盖。
// 上述代码无法编译，因为在 lambda 内部 ammo 被视为 const。为了允许修改已捕获的变量，我们可以将 lambda 标记为 mutable ：
#include <array>
#include <iostream>
#include <algorithm>

int main()
{
    std::array areas{100, 25, 121, 40, 56};

    int width{};
    int height{};

    std::cout << "Enter width and height: ";
    std::cin >> width >> height;

    // We store areas, but the user entered width and height.
    // We need to calculate the area before we can search for it.
    auto found{std::find_if(areas.begin(), areas.end(),
                            // Declare a new variable that's visible only to the lambda.
                            // The type of userArea is automatically deduced to int.
                            [userArea{width * height}](int knownArea)
                            {
                                return userArea == knownArea;
                            })};

    if (found == areas.end())
    {
        std::cout << "I don't know this area :(\n";
    }
    else
    {
        std::cout << "Area found :)\n";
    }

    return 0;
}