#include <iostream>

class Base
{
public:
    // Here's our overloaded operator<<
    friend std::ostream &operator<<(std::ostream &out, const Base &b)
    {
        // Call virtual function identify() to get the string to be printed
        out << b.identify();
        return out;
    }

    // We'll rely on member function identify() to return the string to be printed
    // Because identify() is a normal member function, it can be virtualized
    virtual std::string identify() const
    {
        return "Base";
    }
};

class Derived : public Base
{
public:
    // Here's our override identify() function to handle the Derived case
    std::string identify() const override
    {
        return "Derived";
    }
};

int main()
{
    Base b{};
    std::cout << b << '\n';

    Derived d{};
    std::cout << d << '\n'; // note that this works even with no operator<< that explicitly handles Derived objects

    Base &bref{d};
    std::cout << bref << '\n';
    /*
    Base
    Derived
    Derived

    In the case of Base b, operator<< is called with parameter b referencing the Base object. Virtual function call b.identify() thus resolves to Base::identify(), which returns “Base” to be printed. Nothing too special here.
    在 Base b 的情况下， operator<< 被调用时参数 b 引用了 Base 对象。因此虚函数调用 b.identify() 解析为 Base::identify() ，它返回要打印的“Base”。这里没什么特别的。

    In the case of Derived d, the compiler first looks to see if there’s an operator<< that takes a Derived object. There isn’t one, because we didn’t define one. Next the compiler looks to see if there’s an operator<< that takes a Base object. There is, so the compiler does an implicit upcast of our Derived object to a Base& and calls the function (we could have done this upcast ourselves, but the compiler is helpful in this regard). Because parameter b is referencing a Derived object, virtual function call b.identify() resolves to Derived::identify(), which returns “Derived” to be printed.
    对于 Derived d ，编译器首先会查找是否存在接受 Derived 对象的 operator<< 。由于我们没有定义这样的函数，因此不存在。接着编译器会查找是否存在接受 Base 对象的 operator<< 。确实存在这样的函数，于是编译器将我们的 Derived 对象隐式向上转型为 Base&并调用该函数（我们本可以自行完成这个向上转型，但编译器在这方面很贴心）。由于参数 b 引用的是 Derived 对象，虚函数调用 b.identify() 会解析为 Derived::identify() ，从而返回要打印的"Derived"。

    Note that we don’t need to define an operator<< for each derived class! The version that handles Base objects works just fine for both Base objects and any class derived from Base!
    注意，我们不需要为每个派生类定义 operator<< ！处理基类对象的版本对于基类对象以及任何从基类派生的类都能正常工作！

    The third case proceeds as a mix of the first two. First, the compiler matches variable bref with operator<< that takes a Base reference. Because parameter b is referencing a Derived object, b.identify() resolves to Derived::identify(), which returns “Derived”.
    第三种情况是前两种情况的混合。首先，编译器将变量 bref 与接受 Base 引用的 operator<< 进行匹配。由于参数 b 引用的是一个 Derived 对象， b.identify() 解析为 Derived::identify() ，返回"Derived"。
    */
    return 0;
}