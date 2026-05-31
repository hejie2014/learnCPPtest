#include <iostream>

class Pair
{
private:
    int m_x{};
    int m_y{};

public:
    constexpr Pair(int x, int y) : m_x{x}, m_y{y} {}

    constexpr int greater() const // constexpr and const
    {
        return (m_x > m_y ? m_x : m_y);
    }

    constexpr void reset() // constexpr but non-const
    {
        m_x = m_y = 0; // non-const member function can change members
    }

    constexpr const int &getX() const { return m_x; }
};

// This function is constexpr
constexpr Pair zero()
{
    Pair p{1, 2}; // p is non-const
    p.reset();    // okay to call non-const member function on non-const object
    return p;
}
/*
在逐步分析这个示例时，请记住：

A non-const member function can modify members of non-const objects.
非 const 成员函数可以修改非 const 对象的成员。
A constexpr member function can be called in either runtime contexts or compile-time contexts.
constexpr 成员函数可以在运行时上下文或编译时上下文中调用。
*/
int main()
{ // 在 p1 的情况下， p1 是非 const 的。因此，我们可以调用非 const 成员函数 p1.reset() 来修改 p1 。 reset() 是 constexpr 这一事实在此无关紧要，因为我们所做的任何操作都不需要编译时求值。
    Pair p1{3, 4};
    p1.reset();                     // okay to call non-const member function on non-const object
    std::cout << p1.getX() << '\n'; // prints 0
                                    /*
                                    p2 的情况类似。在这种情况下， p2 的初始化器是对 zero() 的函数调用。尽管 zero() 是一个 constexpr 函数，但在此处它是在运行时上下文中被调用的，其行为与普通函数无异。在 zero() 内部，我们实例化了非常量的 p ，对其调用了非常量的成员函数 p.reset() ，然后返回了 p 。返回的 Pair 被用作 p2 的初始化器。 zero() 和 reset() 是 constexpr 这一事实在此情况下并不重要，因为我们所做的任何操作都不需要编译时求值。
                                    */
    Pair p2{zero()};                // zero() will be evaluated at runtime
    p2.reset();                     // okay to call non-const member function on non-const object
    std::cout << p2.getX() << '\n'; // prints 0
                                    /*
                                    p3 的情况很有趣。由于 p3 是 constexpr，它必须有一个常量表达式初始化器。因此，对 zero() 的调用必须在编译时求值。而且由于我们在编译时上下文中求值，只能调用 constexpr 函数。在 zero() 内部， p 是非 const 的（这是允许的，即使我们在编译时求值）。然而，由于我们在编译时上下文中，用于创建 p 的构造函数必须是 constexpr。就像 p2 的情况一样，我们被允许在非 const 对象 p 上调用非 const 成员函数 p.reset() 。但由于我们在编译时上下文中， reset() 成员函数必须是 constexpr。然后该函数返回 p ，用于初始化 p3 。
                                    */
    constexpr Pair p3{zero()};      // zero() will be evaluated at compile-time
                                    //    p3.reset();                   // Compile error: can't call non-const member function on const object
    std::cout << p3.getX() << '\n'; // prints 0

    return 0;
}