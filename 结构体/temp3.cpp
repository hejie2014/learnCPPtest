#include <iostream>
#include <string>
#include <string_view>

struct Owner
{
    std::string name{}; // std::string is an owner
};

struct Viewer
{
    std::string_view name{}; // std::string_view is a viewer
};

// getName() returns the user-entered string as a temporary std::string
// This temporary std::string will be destroyed at the end of the full expression
// containing the function call.
std::string getName()
{
    std::cout << "Enter a name: ";
    std::string name{};
    std::cin >> name;
    return name;
}
/*
getName() 函数将用户输入的名称作为临时 std::string 返回。这个临时返回值会在调用该函数的完整表达式结束时被销毁。
对于 o 的情况，这个临时 std::string 被用来初始化 o.name 。由于 o.name 是一个 std::string ， o.name 会复制这个临时 std::string 。随后临时 std::string 被销毁，但 o.name 不受影响，因为它是一个副本。当我们在后续语句中打印 o.name 时，结果符合预期。
对于 v 的情况，这个临时 std::string 被用来初始化 v.name 。由于 v.name 是一个 std::string_view ， v.name 只是临时 std::string 的一个视图，而非副本。随后临时 std::string 销毁，导致 v.name 悬空。当我们在后续语句中打印 v.name 时，将引发未定义行为。
*/
int main()
{
    Owner o{getName()};                                   // The return value of getName() is destroyed just after initialization
    std::cout << "The owners name is " << o.name << '\n'; // ok
    // getName()返回一个临时对象，在初始化后就销毁了，而Viewer v试图引用这个已经销毁的对象，导致未定义行为。
    Viewer v{getName()};                                   // The return value of getName() is destroyed just after initialization
    std::cout << "The viewers name is " << v.name << '\n'; // undefined behavior

    return 0;
}