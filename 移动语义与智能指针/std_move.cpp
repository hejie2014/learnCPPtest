#include <iostream>
#include <string>
#include <utility> // for std::move

template <typename T>
void mySwapMove(T &a, T &b)
{
    T tmp{std::move(a)}; // invokes move constructor
    a = std::move(b);    // invokes move assignment
    b = std::move(tmp);  // invokes move assignment
}

int main()
{

    /*
    In C++11, std::move is a standard library function that casts (using static_cast) its argument into an r-value reference, so that move semantics can be invoked. Thus, we can use std::move to cast an l-value into a type that will prefer being moved over being copied. std::move is defined in the utility header.
在 C++11 中，std::move 是一个标准库函数，它能（通过 static_cast）将参数转换为右值引用，从而触发移动语义。因此，我们可以使用 std::move 将左值转换为更倾向于被移动而非被复制的类型。std::move 定义在 utility 头文件中。
But it’s much more efficient about it. When tmp is initialized, instead of making a copy of x, we use std::move to convert l-value variable x into an r-value. Since the parameter is an r-value, move semantics are invoked, and x is moved into tmp.
但效率要高得多。在初始化 `tmp` 时，我们不再复制 `x`，而是使用 `std::move` 将左值变量 `x` 转换为右值。由于参数是右值，移动语义被触发，`x` 被移动到 `tmp` 中。

With a couple of more swaps, the value of variable x has been moved to y, and the value of y has been moved to x.
经过几次交换操作后，变量 `x` 的值被移动到 `y`，而 `y` 的值被移动到 `x`。
    */
    std::string x{"abc"};
    std::string y{"de"};

    std::cout << "x: " << x << '\n';
    std::cout << "y: " << y << '\n';

    mySwapMove(x, y);

    std::cout << "x: " << x << '\n';
    std::cout << "y: " << y << '\n';

    return 0;
}