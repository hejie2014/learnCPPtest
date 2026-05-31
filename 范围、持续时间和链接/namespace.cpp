#include <iostream>

void print() // this print() lives in the global namespace
{
    std::cout << " there\n";
}
// namespace 命名空间
namespace Foo
{
    void print() // this print() lives in the Foo namespace
    {
        std::cout << "Hello";
    }
}

int main()
{
    Foo::print(); // call print() in Foo namespace
                  // 作用域解析运算符也可以用在标识符前面，而不提供命名空间名称（例如 ::doSomething ）。在这种情况下，标识符（例如 doSomething ）将在全局命名空间中查找。
    ::print();    // call print() in global namespace (same as just calling print() in this case)
                  // ::print() 的作用与直接调用 print() 不带作用域解析符相同，因此在这种情况下使用作用域解析符是多余的
    return 0;
}
// 第二部分：
// 如果一个命名空间内的标识符被使用且没有提供作用域解析，编译器将首先尝试在该命名空间中找到匹配的声明。如果找不到匹配的标识符，编译器将按顺序检查每个包含的命名空间，以查看是否找到匹配项，最后检查全局命名空间。
#include <iostream>

void print() // this print() lives in the global namespace
{
    std::cout << " there\n";
}

namespace Foo
{
    void print() // this print() lives in the Foo namespace
    {
        std::cout << "Hello";
    }

    void printHelloThere()
    {
        // print() 被调用时没有提供作用域解析。因为这种对 print() 的使用在 Foo 命名空间内，编译器将首先检查是否可以找到对 Foo::print() 的声明。由于存在这样的声明，因此调用了 Foo::print() 。
        // 如果未找到 Foo::print() ，编译器将检查包含的命名空间（在这种情况下，全局命名空间）以查看是否可以匹配那里的 print()
        print();   // calls print() in Foo namespace
                   // 没有命名空间（ ::print() ）的情况下使用作用域解析运算符来显式调用 print() 的全局版本。
        ::print(); // calls print() in global namespace
    }
}

int main()
{
    Foo::printHelloThere();

    return 0;
}