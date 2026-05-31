#include <functional>
bool validate(int x, int y, std::function<bool(int, int)> fcn); // std::function method that returns a bool and takes two int parameters
/*
如你所见，返回类型和参数都放在尖括号内，参数位于圆括号中。如果没有参数，圆括号可以留空。

*/

#include <functional>
#include <iostream>

int foo()
{
    return 5;
}

int goo()
{
    return 6;
}

int main()
{
    std::function<int()> fcnPtr{&foo}; // declare function pointer that returns an int and takes no parameters
    fcnPtr = &goo;                     // fcnPtr now points to function goo
    std::cout << fcnPtr() << '\n';     // call the function just like normal

    std::function fcnPtr2{&foo}; // can also use CTAD to infer template arguments

    return 0;
}

using ValidateFunctionRaw = bool (*)(int, int);         // type alias to raw function pointer
using ValidateFunction = std::function<bool(int, int)>; // type alias to std::function