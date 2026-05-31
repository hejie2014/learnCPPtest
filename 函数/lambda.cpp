#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

/*
captureClause:捕获子句
[ captureClause ] ( parameters ) -> returnType
{
    statements;
}
*/
int main()
{
    constexpr std::array<std::string_view, 4> arr{"apple", "banana", "walnut", "lemon"};

    // Define the function right where we use it.
    auto found{std::find_if(arr.begin(), arr.end(),
                            [](std::string_view str) // here's our lambda, no capture clause
                            {
                                return str.find("nut") != std::string_view::npos;
                            })};

    if (found == arr.end())
    {
        std::cout << "No nuts\n";
    }
    else
    {
        std::cout << "Found " << *found << '\n';
    }

    return 0;
}

// Good: Instead, we can store the lambda in a named variable and pass it to the function.
//  使用命名变量存储lambda，并传递给函数；初始化不是函数
/*
For advanced readers  面向进阶读者

In actuality, lambdas aren’t functions (which is part of how they avoid the limitation of C++ not supporting nested functions). They’re a special kind of object called a functor. Functors are objects that contain an overloaded operator() that make them callable like a function.
实际上，lambda 表达式并非函数（这也是它们能规避 C++ 不支持嵌套函数这一限制的部分原因）。它们是一种称为仿函数的特殊对象。仿函数是包含重载 operator() 的对象，使其能够像函数一样被调用。
*/
auto isEven{
    [](int i)
    {
        return (i % 2) == 0;
    }};

return std::all_of(array.begin(), array.end(), isEven);