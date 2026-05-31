#include <array>
#include <iostream>
#include <string>
#include <string_view>

namespace Color
{
    // 定义颜色枚举
    enum Type
    {
        black,
        red,
        blue,
        max_colors
    };

    // use sv suffix so std::array will infer type as std::string_view
    using namespace std::string_view_literals; // for sv suffix
    // 创建一个颜色名称数组
    constexpr std::array colorName{"black"sv, "red"sv, "blue"sv};

    // Make sure we've defined strings for all our colors
    // 判断颜色名称数组与枚举数量是否一致（constexpr）
    static_assert(std::size(colorName) == max_colors);
};

// 根据颜色枚举获取颜色名称
constexpr std::string_view getColorName(Color::Type color)
{
    // We can index the array using the enumerator to get the name of the enumerator
    // 显示static_cast<std::size_t>转换
    return Color::colorName[static_cast<std::size_t>(color)];
}

// Teach operator<< how to print a Color
// std::ostream is the type of std::cout
// The return type and parameter type are references (to prevent copies from being made)!
// 重载<<操作符；如果左操作数是Color::Type枚举类型，则调用重载的<<操作符，否则调用ostream的<<操作符，将枚举值转换成字符串并返回给左操作数
std::ostream &operator<<(std::ostream &out, Color::Type color)
{
    return out << getColorName(color);
}

// Teach operator>> how to input a Color by name
// We pass color by non-const reference so we can have the function modify its value
// 重载>>操作符; 输入颜色名称
std::istream &operator>>(std::istream &in, Color::Type &color)
{
    std::string input{};
    // 获取输入
    std::getline(in >> std::ws, input);

    // Iterate through the list of names to see if we can find a matching name
    // 遍历颜色名称数组;看是否有匹配名称
    for (std::size_t index = 0; index < Color::colorName.size(); ++index)
    {
        if (input == Color::colorName[index])
        {
            // If we found a matching name, we can get the enumerator value based on its index
            color = static_cast<Color::Type>(index);
            return in;
        }
    }

    // We didn't find a match, so input must have been invalid
    // so we will set input stream to fail state
    // 没有匹配，输入无效
    in.setstate(std::ios_base::failbit);

    // On an extraction failure, operator>> zero-initializes fundamental types
    // Uncomment the following line to make this operator do the same thing
    // color = {};
    return in;
}

int main()
{
    auto shirt{Color::blue};
    std::cout << "Your shirt is " << shirt << '\n';

    std::cout << "Enter a new color: ";
    std::cin >> shirt;
    if (!std::cin)
        std::cout << "Invalid\n";
    else
        std::cout << "Your shirt is now " << shirt << '\n';

    return 0;
}