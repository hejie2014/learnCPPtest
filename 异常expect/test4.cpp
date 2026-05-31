#include <iostream>
class Base
{
public:
    Base() {}
    virtual void print() { std::cout << "Base"; }
};

class Derived : public Base
{
public:
    Derived() {}
    void print() override { std::cout << "Derived"; }
};

int main()
{
    try
    {
        try
        {
            throw Derived{};
        }
        catch (Base &b)
        {
            std::cout << "Caught Base b, which is actually a ";
            b.print(); // 基类指向派生类对象，调用派生类方法
            std::cout << '\n';
            throw b; // the Derived object gets sliced here
        }
    }
    /*
    在这种情况下，getIntValue()抛出了一个 Derived 对象，但 catch 块捕获的是 Base 引用。这没问题，因为我们可以用 Base 引用指向 Derived 对象。然而，当我们抛出异常时，抛出的异常是从变量 exception 进行拷贝初始化的。变量 exception 的类型是 Base，因此拷贝初始化的异常类型也是 Base（而非 Derived！）。换句话说，我们的 Derived 对象被切片了！
    */

    catch (Base &b)
    {
        std::cout << "Caught Base b, which is actually a ";
        b.print(); // 发生了切片，基类指向基类对象，调用基类方法
        std::cout << '\n';
    }

    return 0;
}

/*
This prints:  输出：

Caught Base b, which is actually a Derived
Caught Base b, which is actually a Base
The fact that the second line indicates that Base is actually a Base rather than a Derived proves that the Derived object was sliced.
第二行显示 Base 实际上是 Base 而非 Derived，这证明了 Derived 对象被切片了。
*/

// 幸运的是，C++提供了一种方法，可以重新抛出刚刚捕获到的完全相同的异常。具体做法是在 catch 块内直接使用 throw 关键字（不附带任何变量），如下所示：
#include <iostream>
class Base
{
public:
    Base() {}
    virtual void print() { std::cout << "Base"; }
};

class Derived : public Base
{
public:
    Derived() {}
    void print() override { std::cout << "Derived"; }
};

int main()
{
    try
    {
        try
        {
            throw Derived{};
        }
        catch (Base &b)
        {
            std::cout << "Caught Base b, which is actually a ";
            b.print();
            std::cout << '\n';
            throw; // note: We're now rethrowing the object here
        }
    }
    catch (Base &b)
    {
        std::cout << "Caught Base b, which is actually a ";
        b.print();
        std::cout << '\n';
    }

    return 0;
}

/*
This prints:  输出：

Caught Base b, which is actually a Derived
Caught Base b, which is actually a Derived
This throw keyword that doesn’t appear to throw anything in particular actually re-throws the exact same exception that was just caught. No copies are made, meaning we don’t have to worry about performance killing copies or slicing.
这个看似没有抛出任何特定内容的 throw 关键字，实际上会重新抛出刚刚捕获到的同一个异常。不会进行任何复制操作，这意味着我们无需担心影响性能的复制或切片问题。

If rethrowing an exception is required, this method should be preferred over the alternatives.
如果需要重新抛出异常，应优先采用此方法而非其他替代方案。
*/