#include <iostream>

class Base
{
public:
    Base() {}

    friend std::ostream &operator<<(std::ostream &out, const Base &)
    {
        out << "In Base\n";
        return out;
    }
};

class Derived : public Base
{
public:
    Derived() {}

    friend std::ostream &operator<<(std::ostream &out, const Derived &d)
    {
        out << "In Derived\n";
        // static_cast Derived to a Base object, so we call the right version of operator<<
        // 将 Derived 转换为 Base 对象，以便调用正确的 operator<< 版本
        out << static_cast<const Base &>(d);
        return out;
    }
};

int main()
{
    Derived derived{};

    std::cout << derived << '\n';

    return 0;
}
/*
Because a Derived is-a Base, we can static_cast our Derived object into a Base reference, so that the appropriate version of operator<< that uses a Base is called.
由于 Derived 是一种基类，我们可以将 Derived 对象转换为 Base 引用，从而调用使用 Base 的适当版本的 operator<< 。

This prints:  输出：

In Derived
In Base
*/