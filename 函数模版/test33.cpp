#include <iostream>

int foo(int n)
{
    return n + 10;
}

template <typename T>
int foo(T n)
{
    return n;
}

int main()
{
    std::cout << foo(1) << '\n'; // #1

    short s{2};
    std::cout << foo(s) << '\n';      // #2
                                      // 在情况 2 中， foo(s) 与非模板函数 foo(int) 不完全匹配，但参数 s 可以转换为 int ，因此 foo(int) 是一个候选。然而，编译器会更倾向于使用函数模板 foo<T>(T) 来生成精确匹配的 foo<short>(short) 。因此，这里调用的是 foo<short>(short) 。
    std::cout << foo<int>(4) << '\n'; // #3

    std::cout << foo<int>(s) << '\n'; // #4

    std::cout << foo<>(6) << '\n'; // #5
    /*
    11
    2
    4
    2
    6
    */
    return 0;
}