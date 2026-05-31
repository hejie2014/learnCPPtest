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

    Derived(const Derived &) = delete; // not copyable
};

int main()
{
    Derived d{};

    try
    {
        throw d; // compile error: Derived copy constructor was deleted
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
When this program is compiled, the compiler will complain that the Derived copy constructor is not available, and halt compilation.
编译此程序时，编译器会报错指出派生类拷贝构造函数不可用，并终止编译。

Exception objects should not keep pointers or references to stack-allocated objects. If a thrown exception results in stack unwinding (causing the destruction of stack-allocated objects), these pointers or references may be left dangling.
异常对象不应保留指向栈分配对象的指针或引用。如果抛出的异常导致栈展开（导致栈分配对象被销毁），这些指针或引用可能会变成悬空指针。
*/

/*
test3.cpp: In function 'int main()':
test3.cpp:23:15: error: use of deleted function 'Derived::Derived(const Derived&)'
   23 |         throw d; // compile error: Derived copy constructor was deleted
      |               ^
test3.cpp:14:5: note: declared here
   14 |     Derived(const Derived &) = delete; // not copyable
      |     ^~~~~~~
test3.cpp:23:15: note: use '-fdiagnostics-all-candidates' to display considered candidates
   23 |         throw d; // compile error: Derived copy constructor was deleted
      |               ^
test3.cpp:23:15: note:   in thrown expression
*/
