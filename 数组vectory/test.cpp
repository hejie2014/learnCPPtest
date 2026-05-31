#include <iostream>
#include <vector>

template <typename T>
void passByRef(const std::vector<T> &arr)
{
    std::cout << arr[0] << '\n';
}

int main()
{
    std::vector primes{2, 3, 5, 7, 11};
    passByRef(primes); // ok: compiler will instantiate passByRef(const std::vector<int>&)

    std::vector dbl{1.1, 2.2, 3.3};
    passByRef(dbl); // ok: compiler will instantiate passByRef(const std::vector<double>&)

    return 0;
}
// 使用泛型模板或简写函数模板传递 std::vector

#include <iostream>
#include <vector>

template <typename T>
void passByRef(const T &arr) // will accept any type of object that has an overloaded operator[]
{
    std::cout << arr[0] << '\n';
}

int main()
{
    std::vector primes{2, 3, 5, 7, 11};
    passByRef(primes); // ok: compiler will instantiate passByRef(const std::vector<int>&)

    std::vector dbl{1.1, 2.2, 3.3};
    passByRef(dbl); // ok: compiler will instantiate passByRef(const std::vector<double>&)

    return 0;
}
// 在 C++20 中，我们可以使用简写函数模板（通过 auto 参数）来实现相同的功能：
#include <iostream>
#include <vector>

void passByRef(const auto &arr) // abbreviated function template
{
    std::cout << arr[0] << '\n';
}

int main()
{
    std::vector primes{2, 3, 5, 7, 11};
    passByRef(primes); // ok: compiler will instantiate passByRef(const std::vector<int>&)

    std::vector dbl{1.1, 2.2, 3.3};
    passByRef(dbl); // ok: compiler will instantiate passByRef(const std::vector<double>&)

    return 0;
}
#include <iostream>
#include <vector>

// index needs to be an int, not a std::size_t, otherwise we won't be able to detect if the user passes in a negative index
template <typename T>
void printElement(const std::vector<T> &arr, int index)
{
    if (index < 0 || index >= static_cast<int>(arr.size())) // In C++20, could use std::ssize(arr) to avoid the cast
        std::cout << "Invalid index\n";
    else
        std::cout << "The element has value " << arr[static_cast<std::size_t>(index)] << '\n';
}

int main()
{
    std::vector v1{0, 1, 2, 3, 4};
    printElement(v1, 2);
    printElement(v1, 5);

    std::vector v2{1.1, 2.2, 3.3};
    printElement(v2, 0);
    printElement(v2, -1);

    return 0;
}