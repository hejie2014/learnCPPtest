#include <charconv>    // std::from_chars, 用于快速字符串到数值的转换（无需本地化）
#include <iostream>    // std::cin, std::cout, std::getline, std::ws
#include <limits>      // std::numeric_limits
#include <optional>    // std::optional, 表示可能没有值的对象
#include <string>      // std::string, std::getline
#include <string_view> // std::string_view, 轻量级只读字符串视图

/**
 * @brief 尝试从字符串中提取一个正整数年龄
 *
 * @param age 需要解析的字符串视图（不拥有字符串）
 * @return std::optional<int> 如果解析成功且为正数则返回年龄，否则返回空（std::nullopt）
 */
std::optional<int> extractAge(std::string_view age)
{
    int result{};
    // 获取底层 C 风格字符串的结束指针（用于 from_chars 的结束参数）
    const auto end{age.data() + age.length()};

    // 使用 std::from_chars 将字符串转换为整数
    // from_chars 返回一个 from_chars_result，包含错误码 ec 和指向转换结束位置的指针
    // 若 ec 不等于 std::errc{} (默认构造，表示成功) 则说明转换失败（如包含非数字字符、溢出等）
    if (std::from_chars(age.data(), end, result).ec != std::errc{})
    {
        return {}; // 转换失败，返回空的 optional
    }

    // 确保年龄为正数（0 也算无效）
    if (result <= 0)
    {
        return {}; // 年龄不合法，返回空
    }

    return result; // 返回合法的年龄值
}

int main()
{
    int age{}; // 存储最终有效的年龄

    while (true) // 循环直到得到有效输入
    {
        std::cout << "Enter your age: ";
        std::string strAge{}; // 用于保存用户输入的整行字符串

        // 尝试从输入流中读取一行，去掉前导空白（std::ws）
        // std::getline 返回输入流引用，可以隐式转换为 bool
        // 如果读取失败（如 EOF），则执行清理并重试
        if (!std::getline(std::cin >> std::ws, strAge))
        {
            // 输入流出现错误（如 EOF 或其它致命错误）
            std::cin.clear(); // 清除错误标志，恢复流状态
            // 忽略输入缓冲区中剩余的内容，直到换行符，为下一次输入做准备
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue; // 重新尝试
        }

        // 调用 extractAge 解析读入的字符串
        auto extracted{extractAge(strAge)};

        // 如果解析失败（返回空的 optional），则继续循环
        if (!extracted)
            continue;

        // 解析成功，提取 optional 中的值赋给 age，并退出循环
        age = *extracted;
        break;
    }

    // 输出最终确认的年龄
    std::cout << "You entered: " << age << '\n';
}