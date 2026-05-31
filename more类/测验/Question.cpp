//
#include <iostream>
#include <vector>

template <typename T>
void printArray(const std::vector<T> &arr)
{
    for (std::size_t index{0}; index < arr.size(); ++index)
    {
        std::cout << arr[index] << ' ';
    }

    if (arr.size() > 0)
        std::cout << '\n';
}

int main()
{
    std::vector arr{4, 6, 7, 3, 8, 2, 1, 9};

    printArray(arr);

    return 0;
}
// 请用户输入一个介于 1 到 9 之间的值。如果用户输入的值不在 1 到 9 之间，则反复要求输入整数，直到输入正确为止。如果用户输入的数字后面有多余输入，请忽略这些多余输入
// 编写一个函数模板，在数组中搜索用户输入的值。如果该值存在于数组中，则返回该元素的索引；如果该值不在数组中，则返回一个合适的值
// 如果找到了该值，则打印该值及其索引。如果未找到该值，则打印该值并说明未找到。
#include <iostream>
#include <limits>
#include <vector>

template <typename T>
void printArray(const std::vector<T> &arr)
{
    for (std::size_t index{0}; index < arr.size(); ++index)
    {
        std::cout << arr[index] << ' ';
    }

    if (arr.size() > 0)
        std::cout << '\n';
}

template <typename T>
int findIndex(const std::vector<T> &arr, T val)
{
    for (std::size_t index{0}; index < arr.size(); ++index)
    {
        if (arr[index] == val)
            return static_cast<int>(index);
    }

    return -1; // -1 is not a valid index, so we can use it as an error return value
}

int getValidNumber()
{
    // First, read in valid input from user
    int num{};
    do
    {
        std::cout << "Enter a number between 1 and 9: ";
        std::cin >> num;

        // if the user entered an invalid character
        if (!std::cin)
            std::cin.clear(); // reset any error flags

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ignore any extra characters in the input buffer (regardless of whether we had an error or not)

    } while (num < 1 || num > 9);

    return num;
}

int main()
{
    std::vector arr{4, 6, 7, 3, 8, 2, 1, 9};

    int num{getValidNumber()};

    printArray(arr);

    int index{findIndex(arr, num)};

    if (index != -1)
        std::cout << "The number " << num << " has index " << index << '\n';
    else
        std::cout << "The number " << num << " was not found\n";

    return 0;
}
// 额外任务：修改之前的程序，使其能够处理包含非整数数值的 std::vector ，例如 std::vector arr{ 4.4, 6.6, 7.7, 3.3, 8.8, 2.2, 1.1, 9.9 }; 。
#include <iostream>
#include <limits>
#include <vector>

template <typename T>
void printArray(const std::vector<T> &arr)
{
    for (std::size_t index{0}; index < arr.size(); ++index)
    {
        std::cout << arr[index] << ' ';
    }

    if (arr.size() > 0)
        std::cout << '\n';
}

template <typename T>
int findIndex(const std::vector<T> &arr, T val)
{
    for (std::size_t index{0}; index < arr.size(); ++index)
    {
        if (arr[index] == val)
            return static_cast<int>(index);
    }

    return -1; // -1 is not a valid index, so we can use it as an error return value
}

// Passing in low and high allows the compiler to infer the type of the input we want
template <typename T>
T getValidNumber(std::string_view prompt, T low, T high)
{
    // First, read in valid input from user
    T val{};
    do
    {
        std::cout << prompt;
        std::cin >> val;

        // if the user entered an invalid character
        if (!std::cin)
            std::cin.clear(); // reset any error flags

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ignore any extra characters in the input buffer (regardless of whether we had an error or not)

    } while (val < low || val > high);

    return val;
}

int main()
{
    std::vector arr{4.4, 6.6, 7.7, 3.3, 8.8, 2.2, 1.1, 9.9};

    auto num{getValidNumber("Enter a number between 1 and 9: ", 1.0, 9.0)};

    printArray(arr);

    int index{findIndex(arr, num)};

    if (index != -1)
        std::cout << "The number " << num << " has index " << index << '\n';
    else
        std::cout << "The number " << num << " was not found\n";

    return 0;
}
// 编写一个函数模板，用于查找 std::vector 中的最大值。如果向量为空，则返回元素类型的默认值。
#include <iostream>
#include <vector>

template <typename T>
T findMax(const std::vector<T> &arr)
{
    std::size_t length{arr.size()};

    if (length == 0)
        return T{};

    T max{arr[0]}; // Set the max seen to the first element

    // Iterate through any remaining elements looking for a larger value
    for (std::size_t index{1}; index < length; ++index)
    {
        if (arr[index] > max)
            max = arr[index];
    }

    return max;
}

int main()
{
    std::vector data1{84, 92, 76, 81, 56};
    std::cout << findMax(data1) << '\n';

    std::vector data2{-13.0, -26.7, -105.5, -14.8};
    std::cout << findMax(data2) << '\n';

    std::vector<int> data3{};
    std::cout << findMax(data3) << '\n';

    return 0;
}