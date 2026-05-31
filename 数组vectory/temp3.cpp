// 定义一个包含以下名字的 std::vector ：“Alex”、“Betty”、“Caroline”、“Dave”、“Emily”、“Fred”、“Greg”和“Holly”。让用户输入一个名字。使用基于范围的 for 循环来检查用户输入的名字是否在数组中。
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

int main()
{
    std::vector<std::string_view> names{"Alex", "Betty", "Caroline", "Dave",
                                        "Emily", "Fred", "Greg", "Holly"};

    std::cout << "Enter a name: ";
    std::string username{};
    std::cin >> username;

    bool found{false};

    // We will be explicit about expecting `name` to be a std::string_view here
    // That way if `names` is ever changed to an expensive to copy type
    // (like std::string), we won't end up making expensive copies.
    // 使用found这个标志来判定输入的姓名是否在数组中
    for (std::string_view name : names)
    {
        if (name == username)
        {
            found = true;
            break;
        }
    }

    if (found)
        std::cout << username << " was found.\n";
    else
        std::cout << username << " was not found.\n";

    return 0;
}

//
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

template <typename T>
bool isValueInArray(const std::vector<T> &arr, const T &value)
{
    // we'll use a reference since we don't know if T is expensive to copy
    for (const auto &a : arr)
    {
        if (a == value)
            return true;
    }

    return false;
}

// ... existing code ...

/**
 * @brief 主函数：演示如何使用模板函数在 std::vector<std::string_view> 中查找用户输入的名字
 *
 * 该程序创建一个包含多个名字的向量，提示用户输入一个名字，
 * 然后使用 isValueInArray 模板函数检查该名字是否存在于向量中，
 * 并输出查找结果。
 *
 * @return int 程序退出状态码，成功返回 0
 */
int main()
{
    std::vector<std::string_view> names{"Alex", "Betty", "Caroline", "Dave",
                                        "Emily", "Fred", "Greg", "Holly"};

    std::cout << "Enter a name: ";
    std::string username{};
    std::cin >> username;

    /**
     * 通过显式指定 std::string_view 作为函数模板参数，
     * 编译器会将 username 隐式转换为 std::string_view 以匹配参数类型
     */
    bool found{isValueInArray<std::string_view>(names, username)};

    /**
     * 以下方式也是可行的。如果依赖模板参数推导而不是显式指定，
     * 编译器不会进行隐式转换，因此需要确保 username 具有预期的类型
     * bool found{ isValueInArray(names, static_cast<std::string_view>(username)) };
     */

    if (found)
        std::cout << username << " was found.\n";
    else
        std::cout << username << " was not found.\n";

    return 0;
}