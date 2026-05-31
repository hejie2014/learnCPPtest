#include <functional> // std::reference_wrapper
#include <iostream>
#include <vector>
#include <string>

/*
 * 主函数演示了如何使用 std::reference_wrapper 来存储字符串引用
 * 以及如何通过引用修改原始字符串
 */
int main()
{
    // 创建两个字符串对象 Tom 和 Berta
    std::string tom{"Tom"};
    std::string berta{"Berta"};

    // 创建一个 vector，存储 std::reference_wrapper<std::string> 类型的元素
    // 这些字符串是通过引用存储的，而不是值
    std::vector<std::reference_wrapper<std::string>> names{tom, berta}; // these strings are stored by reference, not value

    // 创建第三个字符串对象 Jim
    std::string jim{"Jim"};

    // 将 jim 添加到 names vector 的末尾
    names.emplace_back(jim);

    // 遍历 names vector 中的每个元素
    for (auto name : names)
    {
        // Use the get() member function to get the referenced string.
        // 获取name指向的字符串，并在其末尾添加" Beam"
        // 当你想要从 std::reference_wrapper 中取出你的对象时，可以使用 get() 成员函数。
        name.get() += " Beam";
    }

    std::cout << jim << '\n'; // prints Jim Beam

    return 0;
}