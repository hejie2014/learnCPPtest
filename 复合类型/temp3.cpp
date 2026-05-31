#include <iostream>
/*
In case 1, a temporary object of type double is created and initialized with int value 5. Then const double& r1 is bound to that temporary double object.
在情况 1 中，创建了一个类型为 double 的临时对象，并用整数值 5 对其进行初始化。随后， const double& r1 被绑定到该临时 double 对象上。

In case 2, a temporary object of type int is created and initialized with char value a. Then const int& r2 is bound to that temporary int object.
在情况 2 中，会创建一个 int 类型的临时对象，并用字符值 a 对其进行初始化。然后 const int& r2 会绑定到该临时 int 对象上。

In both cases, the type of the reference and the type of the temporary match.
在这两种情况下，引用的类型与临时对象的类型相匹配。
*/
int main()
{
    // case 1
    const double &r1{5}; // temporary double initialized with value 5, r1 binds to temporary

    std::cout << r1 << '\n'; // prints 5

    // case 2
    char c{'a'};
    const int &r2{c}; // temporary int initialized with value 'a', r2 binds to temporary

    std::cout << r2 << '\n'; // prints 97 (since r2 is a reference to int)

    return 0;
}