// h/t to reader yellowEmu for the first draft of this program
#include <iostream>

class Doomed
{
public:
    ~Doomed()
    {
        std::cout << "Doomed destructed\n";
    }
};

void thrower()
{
    std::cout << "Throwing exception\n";
    throw 1;
}

void pt()
{
    std::cout << "pt (potentally throwing) called\n";
    // This object will be destroyed during stack unwinding (if it occurs)
    Doomed doomed{};
    thrower();
    std::cout << "This never prints\n";
}

void nt() noexcept
{
    std::cout << "nt (noexcept) called\n";
    // This object will be destroyed during stack unwinding (if it occurs)
    Doomed doomed{};
    thrower();
    std::cout << "this never prints\n";
}

void tester(int c) noexcept
{
    std::cout << "tester (noexcept) case " << c << " called\n";
    try
    {
        (c == 1) ? pt() : nt();
    }
    catch (...)
    {
        std::cout << "tester caught exception\n";
    }
}

int main()
{
    std::cout << std::unitbuf;   // flush buffer after each insertion
    std::cout << std::boolalpha; // print boolean as true/false
    tester(1);
    std::cout << "Test successful\n\n";
    tester(2);
    std::cout << "Test successful\n";
    /*
    tester (noexcept) case 2 called
     nt (noexcept) called
     Throwing exception
     terminate called after throwing an instance of 'int'
     1. Doomed并没有被析构
     2. nt是noexcept的，所以不会抛出异常
     3. 程序终止
    */
    return 0;
}
/*
tester (noexcept) case 1 called
pt (potentally throwing) called
Throwing exception
Doomed destructed
tester caught exception
Test successful

tester (noexcept) case 2 called
nt (noexcept) called
Throwing exception
terminate called after throwing an instance of 'int'


Let’s explore what’s happening here in more detail. Note that tester is a noexcept function, and thus promises not to expose any exception to the caller (main).
让我们更详细地探讨这里发生了什么。注意 tester 是一个 noexcept 函数，因此承诺不会向调用者暴露任何异常（ main ）。

The first case illustrates that noexcept functions can call potentially throwing functions and even handle any exceptions those functions throw. First, tester(1) is called, which calls potentially throwing function pt , which calls thrower, which throws an exception. The first handler for this exception is in tester, so the exception unwinds the stack (destroying local variable doomed in the process), and the exception is caught and handled within tester. Because tester does not expose this exception to the caller (main), there is no violation of noexcept here, and control returns to main.
第一个案例说明了 noexcept 函数可以调用可能抛出异常的函数，甚至可以处理这些函数抛出的任何异常。首先，调用 tester(1) ，它会调用可能抛出异常的函数 pt ，而 pt 又调用 thrower ， thrower 抛出一个异常。该异常的第一个处理程序位于 tester 中，因此异常会展开堆栈（在此过程中销毁局部变量 doomed ），并在 tester 中被捕获和处理。由于 tester 没有将此异常暴露给调用者（ main ），因此没有违反 noexcept 规则，控制权返回到 main 。

The second case illustrates what happens when a noexcept function tries to pass an exception back to its caller. First, tester(2) is called, which calls non-throwing function nt, which calls thrower, which throws an exception. The first handler for this exception is in tester. However, nt is noexcept, and to get to the handler in tester, the exception would have to propagate to the caller of nt. That is a violation of the noexcept of nt, and so std::terminate is called, and our program is aborted immediately. On the author’s machine, the stack was not unwound (as illustrated by doomed not being destroyed).
第二种情况展示了当一个 noexcept 函数试图将异常传递回其调用者时会发生什么。首先， tester(2) 被调用，它调用非抛出函数 nt ， nt 又调用 thrower ， thrower 抛出一个异常。该异常的第一个处理程序位于 tester 中。然而， nt 被声明为 noexcept，要到达 tester 中的处理程序，异常必须传播到 nt 的调用者。这违反了 nt 的 noexcept 约束，因此 std::terminate 被调用，程序立即终止。在作者的机器上，栈没有被展开（如 doomed 未被销毁所示）
*/