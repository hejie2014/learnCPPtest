#include <iostream>

int main()
{
    std::cout << (true ? 1 : 2) << '\n'; // okay: both operands have matching type int

    std::cout << (false ? 1 : 2.2) << '\n'; // okay: int value 1 converted to double

    std::cout << (true ? (int)-1 : 2u) << '\n'; // surprising result: -1 converted to unsigned int, result out of range

    return 0;
}
// 其中一个表达式是整数，另一个是 C 风格的字符串字面量。编译器无法自己找到匹配的类型，因此会导致编译错误。
#include <iostream>
#include <string>

int main()
{
    int x{5}; // intentionally non-constexpr for this example

    // We can explicitly(显示) convert the types to match
    std::cout << ((x != 5) ? std::to_string(x) : std::string{"x is 5"}) << '\n';

    // Or use an if-else statement
    if (x != 5)
        std::cout << x << '\n';
    else
        std::cout << "x is 5" << '\n';

    return 0;
}