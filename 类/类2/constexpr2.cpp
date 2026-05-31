#include <iostream>

class Pair
{
private:
    int m_x{};
    int m_y{};

public:
    constexpr Pair(int x, int y) : m_x{x}, m_y{y} {}

    constexpr int greater() const
    {
        return (m_x > m_y ? m_x : m_y);
    }
};

constexpr int init()
{
    Pair p{5, 6};       // requires constructor to be constexpr when evaluated at compile-time
    return p.greater(); // requires greater() to be constexpr when evaluated at compile-time
}

int main()
{
    constexpr int g{init()}; // init() evaluated in compile-time context
    std::cout << g << '\n';

    return 0;
}
/*
请记住，constexpr 函数可以在运行时或编译时求值。当 constexpr 函数在编译时求值时，它只能调用能够在编译时求值的函数。对于类类型而言，这意味着 constexpr 成员函数。
由于 g 是 constexpr， init() 必须在编译时求值。在 init() 函数中，我们将 p 定义为非 constexpr/非 const（因为可以这样做，而非应该这样做）。尽管 p 未被定义为 constexpr， p 仍需在编译时创建，因此需要 constexpr 的 Pair 构造函数。同理，为了让 p.greater() 在编译时求值， greater() 必须是 constexpr 成员函数。若 Pair 构造函数或 greater() 不是 constexpr，编译器将报错。
*/