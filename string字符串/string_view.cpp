// #include <iostream>
// #include <string_view>

// int main()
// {
//     constexpr std::string_view s{ "Hello, world!" }; // s is a string symbolic constant
//     std::cout << s << '\n'; // s will be replaced with "Hello, world!" at compile-time
//  //这使得在需要字符串符号常量时， constexpr std::string_view 成为首选选择。
//     return 0;
// }
#include <iostream>
#include <string>
void printString(std::string str)
{
    std::cout << str << '\n';
}

int main()
{
    std::string_view sv{"Hello World"};

    // printString(sv); This code cannot run because string_view cannot be implicitly
    // create a string variable and convert string_view to string

    std::string s{sv};
    printString(s); // This line can run properly now.

    // Or convert the string_view value to a string through an explicit conversion
    // static_cast
    printString(static_cast<std::string>(sv));

    // assignment will change the content viewed by std::string_view

    std::string name{"Alex123"};
    std::string_view sv1{name}; // sv is now viewing name
    name = "Asun";
    // name = "Asunami";
    //  quesion 1   why it can be changed?

    // quesion 2   here would print Asun     only 4 words      --why??
    std::cout << sv1 << '\n'; // prints Alex  no! after change it prints asun?
    // Asun sv1指向name 并存储4个字符，所以name更改后只能看到4个字符
    sv1 = "John";             // sv is now viewing "John" (does not change name)
    std::cout << sv1 << '\n'; // prints John

    std::cout << name << '\n'; // prints Alex  after change :asunami
    // Asunami
    return 0;
}