#include <array>
#include <iostream>

template <typename T, std::size_t N> // note that this template parameter declaration matches the one for std::array
void passByRef(const std::array<T, N> &arr)
{
    static_assert(N != 0); // fail if this is a zero-length std::array

    std::cout << arr[0] << '\n';
}

int main()
{
    std::array arr{9, 7, 5, 3, 1}; // use CTAD to infer std::array<int, 5>
    passByRef(arr);                // ok: compiler will instantiate passByRef(const std::array<int, 5>& arr)

    std::array arr2{1, 2, 3, 4, 5, 6}; // use CTAD to infer std::array<int, 6>
    passByRef(arr2);                   // ok: compiler will instantiate passByRef(const std::array<int, 6>& arr)

    std::array arr3{1.2, 3.4, 5.6, 7.8, 9.9}; // use CTAD to infer std::array<double, 5>
    passByRef(arr3);                          // ok: compiler will instantiate passByRef(const std::array<double, 5>& arr)

    return 0;
}

// 也可以仅对两个模板参数中的一个进行模板化。在以下示例中，我们仅对 std::array 的长度进行参数化，但元素类型被显式定义为 int ：
#include <array>
#include <iostream>

template <std::size_t N>                      // note: only the length has been templated here
void passByRef(const std::array<int, N> &arr) // we've defined the element type as int
{
    static_assert(N != 0); // fail if this is a zero-length std::array

    std::cout << arr[0] << '\n';
}

int main()
{
    std::array arr{9, 7, 5, 3, 1}; // use CTAD to infer std::array<int, 5>
    passByRef(arr);                // ok: compiler will instantiate passByRef(const std::array<int, 5>& arr)

    std::array arr2{1, 2, 3, 4, 5, 6}; // use CTAD to infer std::array<int, 6>
    passByRef(arr2);                   // ok: compiler will instantiate passByRef(const std::array<int, 6>& arr)

    std::array arr3{1.2, 3.4, 5.6, 7.8, 9.9}; // use CTAD to infer std::array<double, 5>
    passByRef(arr3);                          // error: compiler can't find matching function

    return 0;
}