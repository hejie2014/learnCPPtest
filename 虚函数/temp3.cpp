#include <iostream>
class Base
{
public:
    ~Base() // note: not virtual
    {
        std::cout << "Calling ~Base()\n";
    }
};

class Derived : public Base
{
private:
    int *m_array{};

public:
    Derived(int length)
        : m_array{new int[length]}
    {
    }

    ~Derived() // note: not virtual (your compiler may warn you about this)
    {
        std::cout << "Calling ~Derived()\n";
        delete[] m_array;
    }
};

int main()
{
    Derived *derived{new Derived(5)};
    Base *base{derived};

    delete base;

    return 0;
}
/*
Note: If you compile the above example, your compiler may warn you about the non-virtual destructor (which is intentional for this example). You may need to disable the compiler flag that treats warnings as errors to proceed.
注意：编译上述示例时，编译器可能会针对非虚析构函数发出警告（本示例特意如此设计）。你可能需要禁用"将警告视为错误"的编译器标志才能继续编译。

Because base is a Base pointer, when base is deleted, the program looks to see if the Base destructor is virtual. It’s not, so it assumes it only needs to call the Base destructor. We can see this in the fact that the above example prints:
由于 base 是一个 Base 指针，当 base 被删除时，程序会检查 Base 的析构函数是否为虚函数。它并非虚函数，因此程序假定只需调用 Base 的析构函数。从上述示例的输出中我们可以看出这一点：

Calling ~Base()
*/

#include <iostream>
class Base
{
public:
    virtual ~Base() // note: virtual
    {
        std::cout << "Calling ~Base()\n";
    }
};

class Derived : public Base
{
private:
    int *m_array{};

public:
    Derived(int length)
        : m_array{new int[length]}
    {
    }

    virtual ~Derived() // note: virtual
    {
        std::cout << "Calling ~Derived()\n";
        delete[] m_array;
    }
};

int main()
{
    Derived *derived{new Derived(5)};
    Base *base{derived};

    delete base;

    return 0;
}
/*
Now this program produces the following result:
现在该程序产生如下结果：

Calling ~Derived()
Calling ~Base()
Rule  规则

Whenever you are dealing with inheritance, you should make any explicit destructors virtual.
每当你处理继承关系时，应将所有显式定义的析构函数设为虚函数。
*/