// 你也可以在派生类中将成员函数标记为已删除，从而确保它们完全无法通过派生对象被调用：
#include <iostream>
class Base
{
private:
    int m_value{};

public:
    Base(int value)
        : m_value{value}
    {
    }

    int getValue() const { return m_value; }
};

class Derived : public Base
{
public:
    Derived(int value)
        : Base{value}
    {
    }

    // 将函数标记为已删除
    int getValue() const = delete; // mark this function as inaccessible
};

int main()
{
    Derived derived{7};

    // The following won't work because getValue() has been deleted!
    // 该函数无法工作，因为 getValue() 已被删除！
    std::cout << derived.getValue();

    return 0;
}

/*
In the above example, we’ve marked the getValue() function as deleted. This means that the compiler will complain when we try to call the derived version of the function. Note that the Base version of getValue() is still accessible though. We can call Base::getValue() in one of two ways:
在上面的例子中，我们将 getValue() 函数标记为已删除。这意味着当我们尝试调用派生版本的函数时，编译器会报错。不过请注意，Base 版本的 getValue() 仍然可以访问。我们可以通过以下两种方式之一调用 Base::getValue()：

*/

int main()
{
    Derived derived{7};

    // We can call the Base::getValue() function directly
    std::cout << derived.Base::getValue();

    // Or we can upcast Derived to a Base reference and getValue() will resolve to Base::getValue()
    std::cout << static_cast<Base &>(derived).getValue();

    return 0;
}
/*
If using the casting method, we cast to a Base& rather than a Base to avoid making a copy of the Base portion of derived.
如果使用强制转换方法，我们转换为 Base&而非 Base，以避免复制 derived 的 Base 部分。
*/
