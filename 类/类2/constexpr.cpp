#include <iostream>

struct Pair
{
    int m_x{};
    int m_y{};

    constexpr int greater() const // can evaluate at either compile-time or runtime
    {
        return (m_x > m_y ? m_x : m_y);
    }
};

int main()
{
    Pair p{5, 6};                     // p不是constexpr对象;在编译期无法构造对象
    std::cout << p.greater() << '\n'; // okay: p.greater() evaluates at runtime

    constexpr int g{p.greater()}; // compile error: p not constexpr
    std::cout << g << '\n';
    /*
    我们将 greater() 设为常量表达式函数，因此编译器可以在运行时或编译时对其进行求值。
    当我们在运行时表达式 p.greater() 中调用 std::cout << p.greater() 时，它会在运行时求值。
    然而，当使用 p.greater() 初始化 constexpr 变量 g 时，我们会遇到编译器错误。尽管 greater() 现在是 constexpr，但 p 仍然不是 constexpr，因此 p.greater() 不是常量表达式。
    */
    return 0;
}

#include <iostream>

struct Pair // Pair is an aggregate
{
    int m_x{};
    int m_y{};

    constexpr int greater() const
    {
        return (m_x > m_y ? m_x : m_y);
    }
};

int main()
{                                     // 由于 Pair 是一个聚合体，且聚合体隐式支持 constexpr，因此我们已完成。这可行！由于 p 是 constexpr 类型，而 greater() 是 constexpr 成员函数，因此 p.greater() 是常量表达式，可用于仅允许常量表达式的位置。
    constexpr Pair p{5, 6};           // now constexpr
    std::cout << p.greater() << '\n'; // p.greater() evaluates at runtime or compile-time

    constexpr int g{p.greater()}; // p.greater() must evaluate at compile-time
    std::cout << g << '\n';

    return 0;
}