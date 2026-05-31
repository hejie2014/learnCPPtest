#include <iostream>

class Base
{
public:
    Base() {}
};

class Derived : public Base
{
public:
    Derived() {}
};

int main()
{
    try
    {
        throw Derived();
    }
    catch (const Base &base)
    {
        std::cerr << "caught Base";
    }
    catch (const Derived &derived)
    {
        std::cerr << "caught Derived";
    }

    return 0;
}

/*
n the above example we throw an exception of type Derived. However, the output of this program is:
在上述示例中，我们抛出了一个类型为 Derived 的异常。然而，该程序的输出是：

caught Base
What happened?  发生了什么？

First, as mentioned above, derived classes will be caught by handlers for the base type. Because Derived is derived from Base, Derived is-a Base (they have an is-a relationship). Second, when C++ is attempting to find a handler for a raised exception, it does so sequentially. Consequently, the first thing C++ does is check whether the exception handler for Base matches the Derived exception. Because Derived is-a Base, the answer is yes, and it executes the catch block for type Base! The catch block for Derived is never even tested in this case.
首先，如上所述，派生类会被基类型的处理程序捕获。因为 Derived 继承自 Base，所以 Derived 是一种 Base（它们具有"是一个"的关系）。其次，当 C++试图为抛出的异常寻找处理程序时，它会按顺序进行。因此，C++首先检查 Base 的异常处理程序是否匹配 Derived 异常。由于 Derived 是一种 Base，答案是肯定的，于是它执行 Base 类型的 catch 块！在这种情况下，Derived 的 catch 块甚至从未被测试过。
*/

#include <iostream>

class Base
{
public:
    Base() {}
};

class Derived : public Base
{
public:
    Derived() {}
};

int main()
{
    try
    {
        throw Derived();
    }
    catch (const Derived &derived)
    {
        std::cerr << "caught Derived";
    }
    catch (const Base &base)
    {
        std::cerr << "caught Base";
    }

    return 0;
}

/*
This way, the Derived handler will get first shot at catching objects of type Derived (before the handler for Base can). Objects of type Base will not match the Derived handler (Derived is-a Base, but Base is not a Derived), and thus will “fall through” to the Base handler.
这样，派生类的处理程序将优先捕获派生类类型的对象（在基类的处理程序之前）。基类类型的对象不会匹配派生类的处理程序（派生类是基类的一种，但基类不是派生类的一种），因此会“漏过”到基类的处理程序。
*/