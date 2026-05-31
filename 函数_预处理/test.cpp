#include <iostream>

void foo(){
#define MY_NAME "Alex"
}
/*
尽管看起来 #define MY_NAME “Alex” 在函数 foo 内部被定义，但预处理器并不理解 C++ 的函数等概念。因此，这个程序的行为与 #define MY_NAME “Alex” 要么在函数 foo 之前要么紧随其后定义的程序完全相同。为了避免混淆，通常你希望在函数外部 #define 标识符。
*/
int main()
{
    std::cout << "My name is: " << MY_NAME << '\n'; // My name is: Alex

    return 0;
}

// 一旦预处理程序完成，该文件中定义的所有标识符都将被丢弃。这意味着指令仅在其定义点至定义文件末尾有效。在一个文件中定义的指令对其他文件没有影响（除非它们被包含到另一个文件中）。例如：

// function.cpp:

#include <iostream>

void doSomething()
{
#ifdef PRINT
    std::cout << "Printing!\n";
#endif
#ifndef PRINT
    std::cout << "Not printing!\n";
#endif
}
// main.cpp:
//  链接时，关联器会将 main.cpp 和 function.cpp 组合成一个可执行文件。在这个过程中，main.cpp 中定义的 PRINT 不会影响 function.cpp 中的代码，因为它们是独立的翻译单元。执行 main.cpp 时，main 函数会调用 doSomething()，但由于 function.cpp 中没有定义 PRINT，doSomething() 将输出 "Not printing!"。
void doSomething(); // forward declaration for function doSomething()

#define PRINT

int main()
{
    doSomething(); // 执行函数define对于其他文件没有影响Not printing!

    return 0;
}
/*
尽管在 main.cpp 中定义了 PRINT，但这不会对 function.cpp 中的任何代码产生影响（PRINT 只从定义点开始到 main.cpp 的末尾被定义）。在未来的课程中讨论头文件保护时，这将会产生后果。
*/