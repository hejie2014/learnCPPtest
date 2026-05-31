#include <cmath> // for sqrt() function
#include <iostream>

// A modular square root function
double mySqrt(double x)
{
    // If the user entered a negative number, this is an error condition
    if (x < 0.0)
        throw "Can not take sqrt of negative number"; // throw exception of type const char*

    return std::sqrt(x);
}

int main()
{
    std::cout << "Enter a number: ";
    double x{};
    std::cin >> x;

    try // Look for exceptions that occur within try block and route to attached catch block(s)
    {
        double d = mySqrt(x);
        std::cout << "The sqrt of " << x << " is " << d << '\n';
    }
    // 捕获mySqrt()函数抛出的异常
    catch (const char *exception) // catch exceptions of type const char*
    {
        std::cerr << "Error: " << exception << std::endl;
    }
    /*
     1.调用的函数必须位于ty块内；
     2.必须存在匹配的catch块

    */
    return 0;
}

/*
It does! When the exception is thrown within mySqrt(), there is no handler in mySqrt() to handle the exception. However, the call to mySqrt() (in main()) is within a try block that has an associated matching exception handler. Therefore execution jumps from the throw statement in mySqrt() to the top of the catch block in main() and then resumes.
确实如此！当异常在`mySqrt()`内部被抛出时，`mySqrt()`中没有处理该异常的处理器。但由于对`mySqrt()`的调用（位于`main()`函数中）处于一个`try`块内，且该`try`块关联了匹配的异常处理器，因此执行流程会从`mySqrt()`中的`throw`语句跳转到`main()`中`catch`块的顶部，然后继续执行。

The most interesting part of the above program is that the mySqrt() function can throw an exception, but does not handle this exception itself! This essentially means mySqrt() is willing to say, “Hey, there’s a problem!”, but is unwilling to handle the problem itself. It is, in essence, delegating the responsibility for handling the exception to its caller (the equivalent of how using a return code passes the responsibility of handling an error back to a function’s caller).
上述程序中最有趣的部分是，mySqrt() 函数可以抛出异常，但本身并不处理这个异常！这本质上意味着 mySqrt() 愿意说：“嘿，出问题了！”，但不愿意自己处理这个问题。实际上，它把处理异常的责任委托给了它的调用者（这类似于使用返回码将错误处理的责任传回给函数的调用者）。

At this point, some of you are probably wondering why it’s a good idea to pass errors back to the caller. Why not just make MySqrt() handle its own error? The problem is that different applications may want to handle errors in different ways. A console application may want to print a text message. A windows application may want to pop up an error dialog. In one application, this may be a fatal error, and in another application it may not be. By passing the error out of the function, each application can handle an error from mySqrt() in a way that is the most context appropriate for it! Ultimately, this keeps mySqrt() as modular as possible, and the error handling can be placed in the less-modular parts of the code.
此时，你们中有些人可能会疑惑：为什么要把错误传回给调用者？为何不让 MySqrt() 自行处理错误呢？问题在于，不同的应用程序可能希望以不同方式处理错误。控制台应用程序可能想打印一条文本消息，而 Windows 应用程序可能想弹出一个错误对话框。在一个应用程序中，这可能是致命错误，而在另一个应用程序中则可能不是。通过将错误从函数中传递出去，每个应用程序都能以最适合其上下文的方式处理 mySqrt() 的错误！最终，这使 mySqrt() 保持最大程度的模块化，而错误处理则可以放在代码中模块化程度较低的部分。
*/