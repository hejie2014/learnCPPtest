#include <iostream>

class A
{
public:
    void print()
    {
        std::cout << "A";
    }
    virtual void vprint()
    {
        std::cout << "A";
    }
};
class B : public A
{
public:
    void print()
    {
        std::cout << "B";
    }
    void vprint() override
    {
        std::cout << "B";
    }
};

class C
{
private:
    A m_a{};

public:
    virtual A &get()
    {
        return m_a;
    }
};

class D : public C
{
private:
    B m_b{};

public:
    B &get() override // covariant return type
    {
        return m_b;
    }
};

int main()
{
    // case 1
    D d{};
    d.get().print();
    d.get().vprint();
    std::cout << '\n';

    // case 2
    C c{};
    c.get().print();
    c.get().vprint();
    std::cout << '\n';

    // case 3
    C &ref{d};
    ref.get().print();
    ref.get().vprint();
    std::cout << '\n';

    /*
    BB
    AA
    AB

    n all cases, because get() has a covariant return type, the return type of get() will be the return type of the get() member function of the implicit object.
在所有情况下，由于 get() 具有协变返回类型， get() 的返回类型将是隐式对象的 get() 成员函数的返回类型。

Case 1 is straightforward. In both statements, d.get() calls D::get(), which returns m_b. Because get() is being called on d, which is of type D, the return type of D::get() is used, which is type B&. The calls to print() and vprint() resolve to B::print() and B::vprint() respectively.
情况 1 很直接。在两个语句中， d.get() 调用 D::get() ，返回 m_b 。由于 get() 是在类型为 D 的 d 上调用的，因此使用了 D::get() 的返回类型，即 B& 类型。对 print() 和 vprint() 的调用分别解析为 B::print() 和 B::vprint() 。

Case 2 is also straightforward. In both statements, c.get() calls C::get(), which returns m_a. Because get() is being called on c, which is of type C, the return type of C::get() is used, which is type A&. The calls to print() and vprint() resolve to A::print() and A::vprint() respectively.
情况 2 也很直接。在两个语句中， c.get() 调用 C::get() ，返回 m_a 。由于 get() 是在类型为 C 的 c 上调用的，因此使用了 C::get() 的返回类型，即 A& 类型。对 print() 和 vprint() 的调用分别解析为 A::print() 和 A::vprint() 。

Case 3 is the interesting one. ref is a C& referencing a D. ref.get() is a virtual function, so ref.get() virtually resolves to D::get(), which returns m_b. However, get() has a covariant return type, so the return type of get() is determined by the type of the implicit object that get() is called on. Since ref is a C&, the return type of C::get() is used, which means the return type of ref.get() is A& (referencing object m_b, which is a B).
情况 3 则比较有趣。 ref 是一个引用 D 的 C& 。 ref.get() 是一个虚函数，因此 ref.get() 虚拟解析为 D::get() ，返回 m_b 。然而， get() 具有协变返回类型，因此 get() 的返回类型由调用 get() 的隐式对象的类型决定。由于 ref 是一个 C& ，因此使用了 C::get() 的返回类型，这意味着 ref.get() 的返回类型是 A& （引用对象 m_b ，它是一个 B ）。

Because the return type of ref.get() is an A&, non-virtual function call ref.get().print() resolves to A::print().
由于 ref.get() 的返回类型是 A& ，非虚函数调用 ref.get().print() 解析为 A::print() 。

When virtual function ref.get().vprint() is called, virtual function resolution is used. Although the return type of ref.get() is an A&, the object being reference is actually a B. Therefore, B::vprint() is called.
当调用虚函数 ref.get().vprint() 时，会使用虚函数解析机制。虽然 ref.get() 的返回类型是 A& ，但实际引用的对象是 B 。因此， B::vprint() 被调用。
    */

    return 0;
}