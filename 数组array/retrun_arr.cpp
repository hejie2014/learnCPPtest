#include <array>
#include <iostream>
#include <limits>

// return by value
// 模版
template <typename T, std::size_t N>
std::array<T, N> inputArray() // return by value
{
    std::array<T, N> arr{};
    std::size_t index{0};
    while (index < N)
    {
        std::cout << "Enter value #" << index << ": ";
        std::cin >> arr[index];

        if (!std::cin) // handle bad input
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        ++index;
    }

    return arr;
}

int main()
{
    std::array<int, 5> arr{inputArray<int, 5>()};

    std::cout << "The value of element 2 is " << arr[2] << '\n';

    return 0;
}

//

#include <array>
#include <limits>
#include <iostream>

template <typename T, std::size_t N>
void inputArray(std::array<T, N> &arr) // pass by non-const reference
{
    std::size_t index{0};
    while (index < N)
    {
        std::cout << "Enter value #" << index << ": ";
        std::cin >> arr[index];

        if (!std::cin) // handle bad input
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        ++index;
    }
}

int main()
{
    std::array<int, 5> arr{};
    inputArray(arr);

    std::cout << "The value of element 2 is " << arr[2] << '\n';

    return 0;
}
/*
The primary advantage of this method is that no copy of the array is ever made, so this is efficient.
此方法的主要优势在于不会创建数组的副本，因此效率很高。

There are also a few downsides:
不过也存在一些缺点：

This method of returning data is non-conventional, and it is not easy to tell that the function is modifying the argument.
这种返回数据的方法非常规，且不易看出该函数正在修改参数。
We can only use this method to assign values to the array, not initialize it.
我们只能使用这种方法给数组赋值，而不能初始化它。
Such a function cannot be used to produce temporary objects.
这样的函数无法用于生成临时对象。
*/
//
#include <array>
#include <iostream>

template <typename T, std::size_t N>
void printArray(const std::array<T, N> &arr)
{
    std::cout << "The array (";

    auto separator{""};
    for (const auto &e : arr)
    {
        std::cout << separator << e;
        separator = ", ";
    }

    std::cout << ") has length " << N << '\n';
}

int main()
{
    constexpr std::array arr1{1, 4, 9, 16};
    printArray(arr1);

    constexpr std::array arr2{'h', 'e', 'l', 'l', 'o'};
    printArray(arr2);

    return 0;
}