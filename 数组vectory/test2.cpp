#include <iostream>
#include <vector>

// 这个函数的参数类型是模板参数
template <typename T>
void printReverse(const std::vector<T> &arr)
{
    // 0减1 变为-1； 因为是无符号类型，减1会变为最大值；导致死循环
    // 首先，只要 index >= 0 为真（换句话说，只要 index 为正数），我们的循环就会一直执行，而当 index 为无符号类型时，该条件始终成立。因此，循环永远不会终止。
    for (std::size_t index{arr.size() - 1}; index >= 0; --index) // index is unsigned
    {
        std::cout << arr[index] << ' ';
    }

    std::cout << '\n';
}

int main()
{
    std::vector arr{4, 6, 7, 3, 8, 2, 1, 9};

    printReverse(arr);

    return 0;
}