#include <functional>

int main()
{
    // A regular function pointer. Only works with an empty capture clause (empty []).
    double (*addNumbers1)(double, double){
        [](double a, double b)
        {
            return a + b;
        }};

    addNumbers1(1, 2);

    // Using std::function. The lambda could have a non-empty capture clause (discussed next lesson).
    std::function addNumbers2{// note: pre-C++17, use std::function<double(double, double)> instead
                              [](double a, double b)
                              {
                                  return a + b;
                              }};

    addNumbers2(3, 4);

    // Using auto. Stores the lambda with its real type.
    auto addNumbers3{
        [](double a, double b)
        {
            return a + b;
        }};

    addNumbers3(5, 6);

    return 0;
}
/*
使用 lambda 实际类型的唯一方式是通过 auto 。与 std::function 相比， auto 还具有零开销的优势。
*/

#include <functional>
#include <iostream>

// Case 1: use a `std::function` parameter
void repeat1(int repetitions, const std::function<void(int)> &fn)
{
    for (int i{0}; i < repetitions; ++i)
        fn(i);
}

// Case 2: use a function template with a type template parameter
template <typename T>
void repeat2(int repetitions, const T &fn)
{
    for (int i{0}; i < repetitions; ++i)
        fn(i);
}

// Case 3: use the abbreviated function template syntax (C++20)
void repeat3(int repetitions, const auto &fn)
{
    for (int i{0}; i < repetitions; ++i)
        fn(i);
}

// Case 4: use function pointer (only for lambda with no captures)
void repeat4(int repetitions, void (*fn)(int))
{
    for (int i{0}; i < repetitions; ++i)
        fn(i);
}

int main()
{
    auto lambda = [](int i)
    {
        std::cout << i << '\n';
    };

    repeat1(3, lambda);
    repeat2(3, lambda);
    repeat3(3, lambda);
    repeat4(3, lambda);

    return 0;
}
/*
In case 1, our function parameter is a std::function. This is nice because we can explicitly see what the parameters and return type of the std::function are. However, this requires the lambda to be implicitly converted whenever the function is called, which adds some overhead. This method also has the benefit of being separable into a declaration (in a header) and a definition (in a .cpp file) if that’s desirable.
在情况 1 中，我们的函数参数是一个 std::function 。这很好，因为我们可以清楚地看到 std::function 的参数和返回类型。然而，这要求每次调用函数时对 lambda 进行隐式转换，这会增加一些开销。如果需要，这种方法还有一个好处，就是可以将声明（放在头文件中）和定义（放在.cpp 文件中）分离开来。

In case 2, we’re using a function template with type template parameter T. When the function is called, a function will be instantiated where T matches the actual type of the lambda. This is more efficient, but the parameters and return type of T are not obvious.
在情况 2 中，我们使用了一个带有类型模板参数 T 的函数模板。当函数被调用时，会实例化一个函数，其中 T 与 lambda 的实际类型相匹配。这种方式效率更高，但 T 的参数和返回类型并不明显。

In case 3, we use C++20’s auto to invoke the abbreviated function template syntax. This generates a function template identical to case 2.
在情况 3 中，我们使用 C++20 的 auto 来调用简写函数模板语法。这会生成一个与情况 2 完全相同的函数模板。

In case 4, the function parameter is a function pointer. Since a lambda with no captures will implicitly convert to a function pointer, we can pass a lambda with no captures to this function.
在情况 4 中，函数参数是一个函数指针。由于无捕获的 lambda 会隐式转换为函数指针，我们可以将无捕获的 lambda 传递给该函数。
*/