#include <iostream>
#include <string_view>

class A
{
public:
    virtual std::string_view getName() const { return "A"; }
};

class B : public A
{
public:
    virtual std::string_view getName() const { return "B"; }
};

class C : public B
{
public:
    // Note: no getName() function here
};

class D : public C
{
public:
    virtual std::string_view getName() const { return "D"; }
};

int main()
{
    C c{};
    A &rBase{c};
    std::cout << rBase.getName() << '\n';

    return 0;
}
/*
B. rBase is an A reference pointing to a C object. Normally rBase.getName() would call A::getName(), but A::getName() is virtual so it instead calls the most derived matching function between A and C. That is B::getName(), which prints B.
B. rBase 是一个指向 C 对象的 A 引用。通常 rBase.getName() 会调用 A::getName()，但由于 A::getName() 是虚函数，因此它会调用 A 和 C 之间最派生匹配函数，即 B::getName()，输出 B。
*/

#include <iostream>
#include <string_view>

class A
{
public:
    virtual std::string_view getName() const { return "A"; }
};

class B : public A
{
public:
    virtual std::string_view getName() const { return "B"; }
};

class C : public B
{
public:
    virtual std::string_view getName() const { return "C"; }
};

class D : public C
{
public:
    virtual std::string_view getName() const { return "D"; }
};

int main()
{
    C c;
    B &rBase{c}; // note: rBase is a B this time
    std::cout << rBase.getName() << '\n';

    return 0;
}

/*
C. This is pretty straightforward, as C::getName() is the most derived matching call between classes B and C.
C. 这相当直接明了，因为在 B 类和 C 类之间，C::getName()是最派生匹配调用。
*/

//
#include <iostream>
#include <string_view>

class A
{
public:
    // note: no virtual keyword
    std::string_view getName() const { return "A"; }
};

class B : public A
{
public:
    virtual std::string_view getName() const { return "B"; }
};

class C : public B
{
public:
    virtual std::string_view getName() const { return "C"; }
};

class D : public C
{
public:
    virtual std::string_view getName() const { return "D"; }
};

int main()
{
    C c{};
    A &rBase{c};
    std::cout << rBase.getName() << '\n';

    return 0;
}
/*
A. Since A is not virtual, when rBase.getName() is called, A::getName() is called.
A. 由于 A 不是虚函数，当调用 rBase.getName()时，实际调用的是 A::getName()。
*/

//
#include <iostream>
#include <string_view>

class A
{
public:
    virtual std::string_view getName() const { return "A"; }
};

class B : public A
{
public:
    // note: no virtual keyword in B, C, and D
    std::string_view getName() const { return "B"; }
};

class C : public B
{
public:
    std::string_view getName() const { return "C"; }
};

class D : public C
{
public:
    std::string_view getName() const { return "D"; }
};

int main()
{
    C c{};
    B &rBase{c}; // note: rBase is a B this time
    std::cout << rBase.getName() << '\n';

    return 0;
}

/*
C. Even though B and C aren’t marked as virtual functions, A::getName() is virtual and B::getName() and C::getName() are overrides. Therefore, B::getName() and C::getName() are considered implicitly virtual, and thus the call to rBase.getName() resolves to C::getName(), not B::getName().
C. 尽管 B 和 C 没有被标记为虚函数，但 A::getName()是虚函数，而 B::getName()和 C::getName()是覆盖函数。因此，B::getName()和 C::getName()被视为隐式虚函数，所以对 rBase.getName()的调用解析为 C::getName()，而不是 B::getName()。
*/

//
#include <iostream>
#include <string_view>

class A
{
public:
    virtual std::string_view getName() const { return "A"; }
};

class B : public A
{
public:
    // Note: Functions in B, C, and D are non-const.
    virtual std::string_view getName() { return "B"; }
};

class C : public B
{
public:
    virtual std::string_view getName() { return "C"; }
};

class D : public C
{
public:
    virtual std::string_view getName() { return "D"; }
};

int main()
{
    C c{};
    A &rBase{c};
    std::cout << rBase.getName() << '\n';

    return 0;
}
/*
A. This one is a little trickier. rBase is an A reference to a C object, so rBase.getName() would normally call A::getName(). But A::getName() is virtual, so it calls the most derived version of the function between A and C. And that is A::getName(). Because B::getName() and C::getName() are not const, they are not considered overrides! Consequently, this program prints A.
A. 这个稍微有点棘手。rBase 是 C 对象的 A 引用，因此 rBase.getName() 通常会调用 A::getName()。但 A::getName() 是虚函数，所以它会调用 A 到 C 之间最派生版本的函数。而最派生版本就是 A::getName()。因为 B::getName() 和 C::getName() 不是 const 函数，所以它们不被视为重写！因此，该程序输出 A。
*/

//

#include <iostream>
#include <string_view>

class A
{
public:
    A() { std::cout << getName(); } // note addition of constructor (getName() now called from here)

    virtual std::string_view getName() const { return "A"; }
};

class B : public A
{
public:
    virtual std::string_view getName() const { return "B"; }
};

class C : public B
{
public:
    virtual std::string_view getName() const { return "C"; }
};

class D : public C
{
public:
    virtual std::string_view getName() const { return "D"; }
};

int main()
{
    C c{};

    return 0;
}
/*
A. Another tricky one. When we create a C object, the A part is constructed first. When the A constructor is called to do this, it calls virtual function getName(). Because the B and C parts of the class aren’t set up yet, this resolves to A::getName().
A. 另一个棘手的问题。当我们创建 C 对象时，A 部分首先被构造。当调用 A 的构造函数来执行此操作时，它会调用虚函数 getName()。由于类的 B 和 C 部分尚未建立，因此这解析为 A::getName()。
*/