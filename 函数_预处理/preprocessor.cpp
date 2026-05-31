// #include <iostream>

// #define MY_NAME "John Doe"

// int main()
// {
//     std::cout << "Hello, " << MY_NAME << "!" << std::endl; // Hello, John Doe!
//     return 0;
// }
//////////////
#include <iostream>

#define PRINT_JOE
#define PRINT_BOB
int main()
{
#ifdef PRINT_JOE
    std::cout << "Joe\n"; // will be compiled since PRINT_JOE is defined
#endif

#ifdef PRINT_BOB
    std::cout << "Bob\n"; // will be excluded since PRINT_BOB is not defined
#endif

    return 0;
}

/////////#ifndef 是#ifdef 的反义词，它允许你检查一个标识符是否尚未被#define 定义。
#include <iostream>

int main()
{
#ifndef PRINT_BOB
    std::cout << "Bob\n";
#endif

    return 0;
}
//条件编译的另一个常见用途是使用#if 0 来排除一段代码被编译（就像它位于注释块内一样）：
#include <iostream>

int main()
{
    std::cout << "Joe\n";

#if 0 // Don't compile anything starting here
    std::cout << "Bob\n";
    std::cout << "Steve\n";
#endif // until this point
#if 1 // Don't compile anything starting here
    std::cout << "Bob\n";
    std::cout << "Steve\n";
#endif // until this point
    return 0;
}
//作为注释块的替代方案，使用#if 0 可以更安全，因为它不会被编译器解析，因此不会引发任何语法错误（例如，如果你在注释块内忘记了关闭一个字符串字面量或括号）。
#include <iostream>

int main()
{
    std::cout << "Joe\n";

#if 0 // Don't compile anything starting here
    std::cout << "Bob\n";
    /* Some
     * multi-line
     * comment here
     */
    std::cout << "Steve\n";
#endif // until this point

    return 0;
}
//
#define FOO 9 // Here's a macro substitution
// ifdef不会替换
#ifdef FOO // This FOO does not get replaced with 9 because it’s part of another preprocessor directive
    std::cout << FOO << '\n'; // This FOO gets replaced with 9 because it's part of the normal code
#endif
