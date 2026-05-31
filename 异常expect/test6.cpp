#include <iostream>

class A
{
private:
    int m_x;

public:
    A(int x) : m_x{x}
    {
    }
};

class B : public A
{
public:
    B(int x)
    try : A{x} // note addition of try keyword here
    {
        if (x <= 0)  // moved this from A to B
            throw 1; // and this too
    }
    catch (...)
    {
        std::cerr << "Exception caught\n";

        // If an exception isn't explicitly thrown here,
        // the current exception will be implicitly rethrown
    }
    // 如果我们没有在构造函数的函数级 catch 块中显式地重新抛出异常，控制流将到达函数级 catch 的末尾，而由于这是一个构造函数，将会发生隐式的重新抛出。结果将是相同的。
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
We get the same output:
我们得到相同的输出：

Exception caught
Oops
*/