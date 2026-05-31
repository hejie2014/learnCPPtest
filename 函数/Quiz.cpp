/*
1a) Create a short program asking the user for two integer inputs and a mathematical operation (‘+’, ‘-‘, ‘*’, ‘/’). Ensure the user enters a valid operation.
1a) 编写一个简短程序，要求用户输入两个整数和一个数学运算符（'+'、'-'、'*'、'/'）。确保用户输入有效的运算符。
*/
#include <iostream>

int getInteger()
{
    std::cout << "Enter an integer: ";
    int x{};
    std::cin >> x;
    return x;
}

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

int main()
{
    int x{getInteger()};
    char op{getOperation()};
    int y{getInteger()};

    return 0;
}

/*
1b) 编写名为 add()、subtract()、multiply() 和 divide() 的函数。这些函数应接受两个整数参数并返回一个整数。
*/

int add(int x, int y)
{
    return x + y;
}

int subtract(int x, int y)
{
    return x - y;
}

int multiply(int x, int y)
{
    return x * y;
}

int divide(int x, int y)
{
    return x / y;
}
/*
1c) 为指向接受两个整数参数并返回整数的函数指针创建类型别名 ArithmeticFunction。使用 std::function，并包含相应的头文件。
*/
#include <functional>
using ArithmeticFunction = std::function<int(int, int)>;

/*
1d) 编写一个名为 getArithmeticFunction() 的函数，该函数接收一个运算符字符，并返回相应的函数作为函数指针。
*/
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
/*
修改你的 main() 函数以调用 getArithmeticFunction()。用你的输入调用该函数的返回值，并打印结果。
*/
#include <iostream>

int main()
{
    int x{getInteger()};
    char op{getOperation()};
    int y{getInteger()};

    ArithmeticFunction fcn{getArithmeticFunction(op)};
    if (fcn)
        std::cout << x << ' ' << op << ' ' << y << " = " << fcn(x, y) << '\n';

    return 0;
}