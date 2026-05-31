#include <algorithm> // std::all_of
#include <cctype>    // std::isalpha, std::isspace
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>

bool isValidName(std::string_view name)
{
    // 判断字符串是否只包含字母和空格
    return std::ranges::all_of(name, [](char ch)
                               {
    // std::isalpha(ch) 判断字符是否为字母; std::isspace(ch) 判断字符是否为空格
    return std::isalpha(ch) || std::isspace(ch); });

    // Before C++20, without ranges
    // return std::all_of(name.begin(), name.end(), [](char ch) {
    //    return std::isalpha(ch) || std::isspace(ch);
    // });
}

int main()
{
    std::string name{};

    do
    {
        std::cout << "Enter your name: ";
        // 获取 输入的字符串，包括空格
        std::getline(std::cin, name); // get the entire line, including spaces
    } while (!isValidName(name));

    std::cout << "Hello " << name << "!\n";
}