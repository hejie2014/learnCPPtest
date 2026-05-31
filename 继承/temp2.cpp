#include <iostream>

class A
{
public:
    A(int a)
    {
        std::cout << "A: " << a << '\n';
    }
};

class B : public A
{
public:
    B(int a, double b)
        : A{a}
    {
        std::cout << "B: " << b << '\n';
    }
};

class C : public B
{
public:
    C(int a, double b, char c)
        : B{a, b}
    {
        std::cout << "C: " << c << '\n';
    }
};

/*
In more detail, here’s what happens:
更详细地说，以下是具体过程：

Memory for c is allocated.
为 c 分配内存。

The C(int, double, char) constructor is called, where a = 5, b = 4.3, c = 'R'.
调用 C(int, double, char) 构造函数，其中 a = 5，b = 4.3，c = 'R'。

The compiler looks to see if we’ve asked for a particular base class constructor. We have! So it calls B(int, double) with a = 5, b = 4.3.
编译器检查我们是否指定了特定的基类构造函数。确实指定了！因此它调用 B(int, double)，参数 a = 5，b = 4.3。

The compiler looks to see if we’ve asked for a particular base class constructor for B. We have! So it calls A(int) with a = 5.
编译器检查是否为 B 指定了特定的基类构造函数。确实指定了！因此它调用 A(int)，参数 a = 5。

The base class A constructor body executes, printing "A: 5".
基类 A 的构造函数体执行，打印 "A: 5"。

The A constructor returns.
A 构造函数返回。

The B constructor body executes, printing "B: 4.3".
B 的构造函数体执行，打印 "B: 4.3"。

The B constructor returns.
B 构造函数返回。

The C constructor body executes, printing "C: R".
C 的构造函数体执行，打印 "C: R"。

The C constructor returns.
C 构造函数返回。
*/

int main()
{
    C c{5, 4.3, 'R'};

    return 0;
}
/*
A: 5
B: 4.3
C: R

In this example, class C is derived from class B, which is derived from class A. So what happens when we instantiate an object of class C?
在这个例子中，类 C 继承自类 B，而类 B 又继承自类 A。那么当我们实例化一个类 C 的对象时会发生什么呢？

First, main() calls C(int, double, char). The C constructor calls B(int, double). The B constructor calls A(int). Because A does not inherit from anybody, this is the first class we’ll construct. A is constructed, prints the value 5, and returns control to B. B is constructed, prints the value 4.3, and returns control to C. C is constructed, prints the value ‘R’, and returns control to main(). And we’re done!
首先，main()调用 C(int, double, char)。C 构造函数调用 B(int, double)。B 构造函数调用 A(int)。由于 A 不继承自任何类，这是我们将要构造的第一个类。A 被构造，打印值 5，并将控制权返回给 B。B 被构造，打印值 4.3，并将控制权返回给 C。C 被构造，打印值'R'，并将控制权返回给 main()。至此完成！

It is worth mentioning that constructors can only call constructors from their immediate parent/base class. Consequently, the C constructor could not call or pass parameters to the A constructor directly. The C constructor can only call the B constructor (which has the responsibility of calling the A constructor).
值得一提的是，构造函数只能调用其直接父类/基类的构造函数。因此，C 构造函数不能直接调用 A 构造函数或向其传递参数。C 构造函数只能调用 B 构造函数（而 B 构造函数负责调用 A 构造函数）。

Destructors  析构函数

When a derived class is destroyed, each destructor is called in the reverse order of construction. In the above example, when c is destroyed, the C destructor is called first, then the B destructor, then the A destructor.
当派生类被销毁时，每个析构函数会按照构造顺序的相反顺序被调用。在上述示例中，当 c 被销毁时，首先调用 C 的析构函数，然后调用 B 的析构函数，最后调用 A 的析构函数。
*/