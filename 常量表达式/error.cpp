#include <iostream>
consteval int goo(int c) // c is not constexpr, and cannot be used in constant expressions
// c 不是 constexpr，不能用于常量表达式
{
    return c;
}

constexpr int foo(int b) // b is not constexpr, and cannot be used in constant expressions
// b 不是 constexpr，不能用于常量表达式
{
    constexpr int b2{b}; // compile error: constexpr variable requires constant expression initializer
    // 编译错误：constexpr 变量需要常量表达式初始化器
    return goo(b); // compile error: consteval function call requires constant expression argument
    // 编译错误：consteval 函数调用需要常量表达式参数
}

int main()
{
    constexpr int a{5};

    std::cout << foo(a); // okay: constant expression a can be used as argument to constexpr function foo()
    // 可以：常量表达式 a 可以作为 constexpr 函数 foo() 的参数
    return 0;
}
