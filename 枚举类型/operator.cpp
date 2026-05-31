#include <iostream>
#include <string_view>

enum Color
{
    black,
    red,
    blue,
};

constexpr std::string_view getColorName(Color color)
{
    switch (color)
    {
    case black:
        return "black";
    case red:
        return "red";
    case blue:
        return "blue";
    default:
        return "???";
    }
}

// Teach operator<< how to print a Color
// std::ostream is the type of std::cout, std::cerr, etc...
// The return type and parameter type are references (to prevent copies from being made)
// 返回ostream对象的引用，允许链式调用；左操作数，右操作数
std::ostream &operator<<(std::ostream &out, Color color)
{
    // 获取对应的字符串
    out << getColorName(color); // print our color's name to whatever output stream out
    // 需要返回out以允许链式调用，例如 std::cout << "Your shirt is " << shirt << '\n';
    return out; // operator<< conventionally returns its left operand

    // The above can be condensed to the following single line:
    // return out << getColorName(color)
}
// 综合来看：当我们调用 std::cout << shirt 时，编译器会发现我们已经重载了 operator<< 以处理 Color 类型的对象。随后，我们的重载 operator<< 函数被调用，其中 std::cout 作为 out 参数，而我们的 shirt 变量（值为 blue ）作为参数 color 。由于 out 是对 std::cout 的引用，且 color 是枚举值 blue 的副本，表达式 out << getColorName(color) 会将 "blue" 打印到控制台。最后， out 被返回给调用者，以便我们能够链式进行后续输出。
int main()
{
    Color shirt{blue};
    std::cout << "Your shirt is " << shirt << '\n'; // it works!

    return 0;
}