
// 尽管标识符 g_x 现在被限制在 namespace Foo 的作用域内，但这个名字仍然是全局可访问的（通过 Foo::g_x ），而 g_x 仍然是一个全局变量。
#include <iostream>

namespace Foo // Foo is defined in the global scope
{
    int g_x{}; // g_x is now inside the Foo namespace, but is still a global variable
}

void doSomething()
{
    // global variables can be seen and used everywhere in the file
    Foo::g_x = 3;
    std::cout << Foo::g_x << '\n';
}

int main()
{
    doSomething();
    std::cout << Foo::g_x << '\n';

    // global variables can be seen and used everywhere in the file
    Foo::g_x = 5;
    std::cout << Foo::g_x << '\n';

    return 0;
}