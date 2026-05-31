#include <array>
#include <cstddef>
#include <iostream>

/*
Warning  警告

The examples in this lesson use a C++17 feature called class template argument deduction to deduce the template arguments for a template variable from its initializer. In the example above, when the compiler sees std::array arr{ 0, 1, 2, 3, 4, 5, 6 };, it will deduce that we want std::array<int, 7> arr { 0, 1, 2, 3, 4, 5, 6 };.
本课中的示例使用了 C++17 的一个特性——` class template argument deduction `，它可以从初始化器中推导出模板变量的模板参数。在上面的例子中，当编译器看到 ` std::array arr{ 0, 1, 2, 3, 4, 5, 6 }; ` 时，它会推导出我们想要 ` std::array<int, 7> arr { 0, 1, 2, 3, 4, 5, 6 }; `。

If your compiler is not C++17 enabled, you’ll get an error that says something like, “missing template arguments before ‘arr’”. In that case, your best bet is to enable C++17, as per lesson 0.12 -- Configuring your compiler: Choosing a language standard. If you can not, you can replace the lines that use class template argument deduction with lines that have explicit template arguments (e.g. replace std::array arr{ 0, 1, 2, 3, 4, 5, 6 }; with std::array<int, 7> arr { 0, 1, 2, 3, 4, 5, 6 };
如果你的编译器未启用 C++17，你会收到类似“在‘arr’之前缺少模板参数”的错误。在这种情况下，最好的办法是按照第 0.12 课——配置编译器：选择语言标准中的说明启用 C++17。如果无法启用，你可以将使用类模板参数推导的行替换为显式指定模板参数的行（例如，将 ` std::array arr{ 0, 1, 2, 3, 4, 5, 6 }; ` 替换为 ` std::array<int, 7> arr { 0, 1, 2, 3, 4, 5, 6 }; `）。

*/
int main()
{
    // In C++17, the type of variable arr is deduced to std::array<int, 7>
    // If you get an error compiling this example, see the warning below
    std::array arr{0, 1, 2, 3, 4, 5, 6};
    std::size_t length{std::size(arr)};

    // while-loop with explicit index
    std::size_t index{0};
    while (index < length)
    {
        std::cout << arr[index] << ' ';
        ++index;
    }
    std::cout << '\n';

    // for-loop with explicit index
    for (index = 0; index < length; ++index)
    {
        std::cout << arr[index] << ' ';
    }
    std::cout << '\n';

    // for-loop with pointer (Note: ptr can't be const, because we increment it)
    for (auto ptr{&arr[0]}; ptr != (&arr[0] + length); ++ptr)
    {
        std::cout << *ptr << ' ';
    }
    std::cout << '\n';

    // range-based for loop
    for (int i : arr)
    {
        std::cout << i << ' ';
    }
    std::cout << '\n';

    return 0;
}