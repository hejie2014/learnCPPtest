/*
现在让我们看另一个例子，我们将要求用户输入他们的电话号码。与用户姓名不同（姓名长度可变且每个字符的验证标准相同），电话号码长度固定，但验证标准取决于字符的位置。因此，我们将采用不同的方法来验证电话号码输入。在这个例子中，我们将编写一个函数，根据预定义的模板检查用户输入是否匹配。模板的工作方式如下：

A # will match any digit in the user input.
# 将匹配用户输入中的任何数字。
A @ will match any alphabetic character in the user input.
@ 将匹配用户输入中的任何字母字符。
A _ will match any whitespace.
一个 _ 将匹配任何空白字符。
A ? will match anything.
一个 ? 将匹配任何内容。
Otherwise, the characters in the user input and the template must match exactly.
否则，用户输入中的字符必须与模板中的字符完全匹配。
*/

#include <algorithm> // std::equal
#include <cctype>    // std::isdigit, std::isspace, std::isalpha
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <string_view>

bool inputMatches(std::string_view input, std::string_view pattern)
{
    // 先检查输入和模式是否具有相同的长度
    if (input.length() != pattern.length())
    {
        return false;
    }

    // This table defines all special symbols that can match a range of user input
    // Each symbol is mapped to a function that determines whether the input is valid for that symbol
    // 定义一个静态常量映射表，用于存储字符与验证函数的对应关系
    static const std::map<char, int (*)(int)> validators{
        // '#' 对应数字验证函数，检查字符是否为数字
        {'#', &std::isdigit},
        // '_' 对应空白字符验证函数，检查字符是否为空白字符
        {'_', &std::isspace},
        // '@' 对应字母验证函数，检查字符是否为字母
        {'@', &std::isalpha},
        // '?' 对应一个匿名函数，总是返回1（表示通过验证）
        {'?', [](int)
         { return 1; }}};

    //  return std::ranges::equal(input, pattern, [](char ch, char mask) -> bool
    // Before C++20, use
    // return std::equal(input.begin(), input.end(), pattern.begin(), [](char ch, char mask) -> bool {
    // ...
    // 逐个比较输入和模式的字符，根据验证函数进行验证
    return std::equal(input.begin(), input.end(), pattern.begin(), [](char ch, char mask) -> bool
                      {
        // 查找模式当前元素在验证器中的位置
        auto found{ validators.find(mask) };
        // 如果找到了对应的验证函数
        if (found != validators.end())
        {
            // The pattern's current element was found in the validators. Call the
            // corresponding function.
            // found是一个迭代器，指向validators中的元素，found->second是一个函数指针；ch是用户输入的字符
            // 调用验证函数，如果验证通过，则返回true
            return (*found->second)(ch);
        }

        // The pattern's current element was not found in the validators. The
        // characters have to be an exact match.
        // 模式当前元素在验证器中未找到，则字符必须完全匹配；比如：（ ），-等
        return ch == mask; }); // end of lambda
}

int main()
{
    std::string phoneNumber{};

    do
    {
        // 要求用户输入电话号码，直到输入符合模式
        std::cout << "Enter a phone number (###) ###-####: ";
        // 从标准输入读取一行数据，存储到phoneNumber中
        std::getline(std::cin, phoneNumber);
    } while (!inputMatches(phoneNumber, "(###) ###-####"));

    std::cout << "You entered: " << phoneNumber << '\n';
}