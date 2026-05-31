#include <iostream>
#include <functional>

// 获取用户输入； 输入一个整数
int getInteger()
{
    std::cout << "Enter an integer: ";
    int x{};
    std::cin >> x;
    return x;
}
// 获取操作符
char getOperation()
{
    char op{};

    do
    {
        std::cout << "Enter an operation ('+', '-', '*', '/'): ";
        std::cin >> op;
    } while (op != '+' && op != '-' && op != '*' && op != '/');

    return op;
}
// 加法
int add(int x, int y)
{
    return x + y;
}
// 减法
int subtract(int x, int y)
{
    return x - y;
}
// 乘法
int multiply(int x, int y)
{
    return x * y;
}
//  除法
int divide(int x, int y)
{
    return x / y;
}
// 使用函数指针；别名
using ArithmeticFunction = std::function<int(int, int)>;
// 根据操作符获取运算函数;
ArithmeticFunction getArithmeticFunction(char op)
{
    switch (op)
    {
    case '+':
        return &add;
    case '-':
        return &subtract;
    case '*':
        return &multiply;
    case '/':
        return &divide;
    }

    return nullptr;
}

int main()
{
    int x{getInteger()};
    char op{getOperation()};
    int y{getInteger()};
    // getArithmeticFunction(op)返回运算函数指针;
    ArithmeticFunction fcn{getArithmeticFunction(op)};
    if (fcn)
        // 运算函数指针不为空，则调用运算函数;
        std::cout << x << ' ' << op << ' ' << y << " = " << fcn(x, y) << '\n';

    return 0;
}