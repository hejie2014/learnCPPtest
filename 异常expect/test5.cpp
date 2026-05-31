#include <iostream>

class A
{
private:
    int m_x;

public:
    A(int x) : m_x{x}
    {
        if (x <= 0)
            throw 1; // Exception thrown here
    }
};

class B : public A
{
public:
    B(int x)
    try : A{x} // note addition of try keyword here
    {
    }
    catch (...) // note this is at same level of indentation as the function itself
    {
        // Exceptions from member initializer list or
        // from constructor body are caught here

        std::cerr << "Exception caught\n";

        throw; // rethrow the existing exception
    }
};

int main()
{
    try
    {
        B b{0};
    }
    catch (int)
    {
        std::cout << "Oops\n";
    }
}

/*
When this program is run, it produces the output:
运行该程序时，输出结果为：

Exception caught
Oops
Let’s examine this program in more detail.
让我们更详细地分析这个程序。

First, note the addition of the try keyword before the member initializer list. This indicates that everything after that point (until the end of the function) should be considered inside of the try block.
首先，注意成员初始化列表前添加的 try 关键字。这表示从该点之后（直到函数结束）的所有内容都应被视为位于 try 区块内。

Second, note that the associated catch block is at the same level of indentation as the entire function. Any exception thrown between the try keyword and the end of the function body will be eligible to be caught here.
其次，请注意关联的 catch 块与整个函数处于相同的缩进层级。在 try 关键字与函数体结束之间抛出的任何异常，都将在此处被捕获。

When the above program runs, variable b begins construction, which calls B’s constructor (which utilizes a function try). B’s constructor calls A’s constructor, which then raises an exception. Because A’s constructor does not handle this exception, the exception propagates up the stack to B’s constructor, where it is caught by the function-level catch of B’s constructor. The catch block prints “Exception caught”, and then rethrows the current exception up the stack, which is caught by the catch block in main(), which prints “Oops”.
当上述程序运行时，变量 b 开始构造，这会调用 B 的构造函数（该构造函数使用了函数 try 块）。B 的构造函数调用 A 的构造函数，随后 A 的构造函数引发异常。由于 A 的构造函数未处理该异常，异常沿调用栈向上传播至 B 的构造函数，并被 B 构造函数中的函数级 catch 块捕获。该 catch 块输出"Exception caught"，然后将当前异常重新抛出到调用栈上层，最终被 main() 中的 catch 块捕获并输出"Oops"。
*/