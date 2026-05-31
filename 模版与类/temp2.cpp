#include <iostream>

template <typename T>
void print(const T &t)
{
    std::cout << t << '\n';
}

void print(double d)
{
    std::cout << std::scientific << d << '\n';
}

int main()
{
    print(5);
    print(6.7);

    return 0;
}
/*
When the compiler goes to resolve print(6.7), it will see that print(double) has already been defined by us, and use that instead of instantiating a version from print(const T&).
当编译器解析 print(6.7) 时，会发现 print(double) 已被我们定义，因此会直接使用该函数，而不会从 print(const T&) 实例化一个版本。

This produces the result:
这将产生结果：

5
6.700000e+000
One nice thing about defining functions this way is that the non-template function doesn’t need to have the same signature as the function template. Note that print(const T&) uses pass by const reference, whereas print(double) uses pass by value.
以这种方式定义函数的一个好处是，非模板函数无需与函数模板具有相同的签名。请注意， print(const T&) 使用常量引用传参，而 print(double) 使用值传参。

Generally, prefer to define a non-template function if that option is available.
通常，如果可行的话，优先选择定义非模板函数。
*/

/*
另一种实现类似结果的方法是使用显式模板特化。显式模板特化（常简称为模板特化）是一种特性，它允许我们为特定类型或值显式定义模板的不同实现。当所有模板参数都被特化时，称为完全特化；当仅部分模板参数被特化时，称为部分特化。

Let’s create a specialization of print<T> when T is a double:
让我们为 print<T> 创建一个特化版本，当 T 是 double 时：
*/

#include <iostream>

// Here's our primary template (must come first)
template <typename T>
void print(const T &t)
{
    std::cout << t << '\n';
}

// A full specialization of primary template print<T> for type double
// Full specializations are not implicitly inline, so make this inline if put in header file
template <>                         // template parameter declaration containing no template parameters
void print<double>(const double &d) // specialized for type double
{
    std::cout << std::scientific << d << '\n';
}

int main()
{
    print(5);
    print(6.7);

    return 0;
}