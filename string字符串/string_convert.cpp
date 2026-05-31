#include <iostream>
#include <string>
#include <string_view>

void printString(std::string str)
{
    std::cout << str << '\n';
}
/*
Explicitly create a std::string with a std::string_view initializer (which is allowed, since this will rarely be done unintentionally)
显式创建一个带有初始化器的 std::string （这是允许的，因为这种情况很少是无意的）
Convert an existing std::string_view to a std::string using static_cast
使用 static_cast 将现有的 std::string_view 转换为 std::string

*/
int main()
{
    std::string_view sv{"Hello, world!"};
    // std::string 会复制其初始化器（这很昂贵），C++不允许隐式地将一个 std::string_view 转换为 std::string 。这是为了防止意外地将 std::string_view 参数传递给 std::string 参数，并无意中在不需要复制的情况下进行昂贵的复制。
    printString(sv);   // compile error: won't implicitly convert std::string_view to a std::string
                       // 显式创建一个带有初始化器的 std::string （这是允许的，因为这种情况很少是无意的）
    std::string s{sv}; // okay: we can create std::string using std::string_view initializer
    printString(s);    // and call the function with the std::string
                    // 使用 static_cast 将现有的 std::string_view 转换为 std::string
    printString(static_cast<std::string>(sv)); // okay: we can explicitly cast a std::string_view to a std::string

    return 0;
}