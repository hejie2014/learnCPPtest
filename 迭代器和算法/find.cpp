#include <algorithm>   // 包含 std::find_if
#include <array>       // 包含 std::array
#include <iostream>    // 包含 std::cout
#include <string_view> // 包含 std::string_view

// 自定义谓词函数：判断字符串中是否含有子串 "nut"
// 参数 str 是一个 string_view，高效查看字符串（不拥有数据）
// 返回 true 表示包含 "nut"，false 表示不包含
bool containsNut(std::string_view str)
{
    // std::string_view::find 返回子串首次出现的位置索引
    // 若未找到，则返回 std::string_view::npos（一个特殊的静态常量，通常为 -1 的无符号版本）
    // 所以通过比较是否为 npos 来判断是否找到
    return str.find("nut") != std::string_view::npos;
}

int main()
{
    // 创建一个包含 4 个 string_view 的数组，它们直接引用字符串字面量
    std::array<std::string_view, 4> arr{"apple", "banana", "walnut", "lemon"};

    // 使用 std::find_if 算法在 arr 中查找第一个满足 containsNut 的元素
    // arr.begin() 和 arr.end() 定义了查找范围
    // containsNut 是一个函数指针，作为谓词（返回 bool 的可调用对象）
    // find_if 返回一个迭代器，指向第一个满足条件的元素；若找不到，返回 arr.end()
    auto found{std::find_if(arr.begin(), arr.end(), containsNut)};

    // 检查是否找到
    if (found == arr.end())
    {
        // 迭代器等于 end() 表示没有找到任何匹配项
        std::cout << "No nuts\n";
    }
    else
    {
        // 找到了，解引用迭代器获得该元素的引用（一个 string_view）
        // 输出该元素的内容
        std::cout << "Found " << *found << '\n';
    }

    return 0;
}