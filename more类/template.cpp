#include <iostream>
#include <string>

// 类模版

template <typename T, typename U, typename V>
class Triad
{
private:
    T m_first{};
    U m_second{};
    V m_third{};

public:
    // 引用
    Triad(const T &first, const U &second, const V &third)
        : m_first{first}, m_second{second}, m_third{third}
    {
    }
    // const成员函数，返回值为const引用
    const T &first() const { return m_first; }
    const U &second() const { return m_second; }
    const V &third() const { return m_third; }

    void print() const;
};

template <typename T, typename U, typename V>
// Triad<T, U, V>注意前缀
void Triad<T, U, V>::print() const
{ // 直接访问成员变量
    std::cout << '[' << m_first << ", " << m_second << ", " << m_third << ']';
}

int main()
{
    Triad<int, int, int> t1{1, 2, 3};
    t1.print();
    std::cout << '\n';
    std::cout << t1.first() << '\n';

    using namespace std::literals::string_literals;
    const Triad t2{1, 2.3, "Hello"s};
    t2.print();
    std::cout << '\n';

    return 0;
}