#include <iostream>

void D() // called by C()
{
    std::cout << "Start D\n";
    std::cout << "D throwing int exception\n";

    throw -1;

    std::cout << "End D\n"; // skipped over
}

void C() // called by B()
{
    std::cout << "Start C\n";
    D();
    std::cout << "End C\n";
}

void B() // called by A()
{
    std::cout << "Start B\n";

    try
    {
        C();
    }
    catch (double) // not caught: exception type mismatch
    {
        std::cerr << "B caught double exception\n";
    }

    try
    {
    }
    catch (int) // not caught: exception not thrown within try
    {
        std::cerr << "B caught int exception\n";
    }

    std::cout << "End B\n";
}

void A() // called by main()
{
    std::cout << "Start A\n";

    try
    {
        B();
    }
    catch (int) // exception caught here and handled
    {
        std::cerr << "A caught int exception\n";
    }
    catch (double) // not called because exception was handled by prior catch block
    {
        std::cerr << "A caught double exception\n";
    }

    // execution continues here after the exception is handled
    std::cout << "End A\n";
}

int main()
{
    std::cout << "Start main\n";

    try
    {
        A();
    }
    catch (int) // not called because exception was handled by A
    {
        std::cerr << "main caught int exception\n";
    }
    std::cout << "End main\n";
    /*
    1. 打印Start main  ==> 调用A()==>打印Start A ===> 调用B()==>打印Start B ===> 调用C()==>打印Start C ===> 调用D()==>打印Start D==>打印D throwing int exception==>抛出-1异常
    2. 这个-1异常D函数没有处理函数；查找C函数没有； 查找B函数没有(只有double的catch)；查找A函数有，A函数的catch(int)捕获到-1异常，打印A caught int exception==>执行catch之后的代码；打印End A==>打印End main
    */
    return 0;
}

/*
Start main
Start A
Start B
Start C
Start D
D throwing int exception
A caught int exception
End A
End main

Let’s examine what happens in this case. The printing of all the “Start” statements is straightforward and doesn’t warrant further explanation. Function D() prints “D throwing int exception” and then throws an int exception. This is where things start to get interesting.
让我们看看这种情况会发生什么。所有"开始"语句的打印都很直接，无需进一步解释。函数 D()打印"D 抛出 int 异常"，然后抛出一个 int 异常。这就是事情开始变得有趣的地方。

Because D() doesn’t handle the exception itself, its callers (the functions up the call stack) are checked to see if one of them can handle the exception. Function C() doesn’t handle any exceptions, so no match is found there.
由于 D() 本身不处理该异常，因此会检查其调用者（调用栈上层的函数），看是否有函数能够处理该异常。函数 C() 不处理任何异常，因此在此处未找到匹配项。

Function B() has two separate try blocks. The try block containing the call to C() has a handler for exceptions of type double, but that does not match our exception of type int (and exceptions do not do type conversion), so no match is found. The empty try block does have an exception handler for exceptions of type int, but this catch block is not considered a match because the call to C() is not within the associated try block.
函数 B()有两个独立的 try 块。包含对 C()调用的 try 块有一个处理 double 类型异常的处理器，但这与我们的 int 类型异常不匹配（异常不会进行类型转换），因此未找到匹配项。空的 try 块确实有一个处理 int 类型异常的处理器，但由于对 C()的调用不在该关联的 try 块内，因此这个 catch 块不被视为匹配项。

A() also has a try block, and the call to B() is within it, so the program looks to see if there is a catch handler for int exceptions. There is! Consequently, A() handles the exception, and prints “A caught int exception”.
A()也有一个 try 块，且对 B()的调用位于其中，因此程序会检查是否存在针对 int 异常的 catch 处理器。确实存在！于是 A()处理了该异常，并打印出"A caught int exception"。

Because the exception has now been handled, control continues normally after the catch blocks within A(). This means A() prints “End A” and then terminates normally.
由于异常已被处理，程序在 A()函数内的 catch 块之后恢复正常执行流程。这意味着 A()会输出"End A"并正常终止。

Control returns to main(). Although main() has an exception handler for int, our exception has already been handled by A(), so the catch block within main() does not get executed. main() simply prints “End main” and then terminates normally.
控制权返回给 main()。尽管 main() 有一个针对 int 类型的异常处理器，但我们的异常已经被 A() 处理了，因此 main() 内部的 catch 块不会被执行。main() 只是打印出“End main”，然后正常终止。

There are quite a few interesting principles illustrated by this program:
这个程序展示了不少有趣的原理：

First, the immediate caller of a function that throws an exception doesn’t have to handle the exception if it doesn’t want to. In this case, C() didn’t handle the exception thrown by D(). It delegated that responsibility to one of its callers up the stack.
首先，抛出异常函数的直接调用者如果不想处理异常，可以不处理。在这个例子中，C() 没有处理 D() 抛出的异常，而是将处理责任委托给了调用栈上层的某个调用者。

Second, if a try block doesn’t have a catch handler for the type of exception being thrown, stack unwinding occurs just as if there were no try block at all. In this case, B() didn’t handle the exception either because it didn’t have the right kind of catch block.
其次，如果 try 块没有针对所抛出异常类型的 catch 处理程序，那么栈展开就会发生，就像根本没有 try 块一样。在这种情况下，B()也没有处理该异常，因为它没有正确类型的 catch 块。

Third, if a function has a matching catch block but the call to the current function did not occur within the associated try block, that catch block isn’t used. We also saw this in B().
第三，如果某个函数存在匹配的 catch 块，但对当前函数的调用并未发生在关联的 try 块内，则该 catch 块不会被使用。我们在 B() 中也看到了这一点。

Finally, once a matching catch block executes, control flow proceeds as normal, starting with the first statement after the last catch block. This was demonstrated by A() handling the error, then continuing with “End A”, and then returning back to the caller. By the time the program got back to main(), the exception had been thrown and handled already -- main() had no idea there even was an exception at all!
最后，一旦匹配的 catch 块执行完毕，控制流将正常进行，从最后一个 catch 块之后的第一条语句开始。这一点在 A()处理错误后，继续执行"End A"，然后返回调用者的过程中得到了体现。当程序回到 main()时，异常已经被抛出并处理完毕——main()甚至完全不知道曾经发生过异常！

As you can see, stack unwinding provides us with some very useful behavior -- if a function does not want to handle an exception, it doesn’t have to. The exception will propagate up the stack until it finds someone who will! This allows us to decide where in the call stack is the most appropriate place to handle any errors that may occur.
如你所见，栈展开为我们提供了一些非常有用的特性——如果某个函数不想处理异常，它完全可以不处理。异常会沿着调用栈向上传播，直到找到愿意处理它的函数！这让我们能够决定在调用栈的哪个位置最适合处理可能发生的错误。

In the next lesson, we’ll take a look at what happens when you don’t capture an exception, and a method to prevent that from happening.
在下一节课中，我们将探讨未捕获异常时会发生什么，以及一种防止这种情况发生的方法。
*/