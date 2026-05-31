#include <iostream>

template <typename T>
struct Pair
{
    T first{};
    T second{};
};

// Here's our alias template
// Alias templates must be defined in global scope
// 可以使用模版来创建别名
template <typename T>
using Coord = Pair<T>; // Coord is an alias for Pair<T>

// Our print function template needs to know that Coord's template parameter T is a type template parameter
template <typename T>
void print(const Coord<T> &c)
{
    std::cout << c.first << ' ' << c.second << '\n';
}

int main()
{
    Coord<int> p1{1, 2}; // Pre C++-20: We must explicitly specify all type template argument
    Coord p2{1, 2};      // In C++20, we can use alias template deduction to deduce the template arguments in cases where CTAD works

    std::cout << p1.first << ' ' << p1.second << '\n';
    print(p2);

    return 0;
}
/*
在此示例中，我们定义了一个名为 Coord 的别名模板，作为 Pair<T> 的别名，其中类型模板参数 T 将由 Coord 别名的使用者定义。 Coord 是别名模板，而 Coord<T> 是 Pair<T> 的实例化类型别名。定义完成后，我们可以在原本使用 Pair 的地方使用 Coord ，在原本使用 Pair<T> 的地方使用 Coord<T> 。

There are a couple of things worth noting about this example.
关于这个示例，有几点值得注意。

First, unlike normal type aliases (which can be defined inside a block), alias templates must be defined in the global scope (as all templates must).
首先，与普通类型别名（可在块内定义）不同，别名模板必须在全局作用域中定义（所有模板都必须如此）。

Second, prior to C++20, we must explicitly specify the template arguments when we instantiate an object using an alias template. As of C++20, we can use alias template deduction, which will deduce the type of the template arguments from an initializer in cases where the aliased type would work with CTAD.
其次，在 C++20 之前，使用别名模板实例化对象时必须显式指定模板参数。从 C++20 开始，我们可以使用别名模板推导功能，当别名类型支持 CTAD（类模板实参推导）时，该功能会根据初始化器推导模板参数的类型。

Third, because CTAD doesn’t work on function parameters, when we use an alias template as a function parameter, we must explicitly define the template arguments used by the alias template. In other words, we do this:
第三，由于 CTAD 不适用于函数参数，当我们将别名模板用作函数参数时，必须显式定义别名模板所使用的模板参数。换句话说，我们需要这样做：

*/