/*
Quiz time  小测验时间

It’s sometimes useful to define data that travels in pairs. Write a templated class named Pair1 that allows the user to define one template type that is used for both values in the pair. The following function should work:
有时定义成对出现的数据很有用。编写一个名为 Pair1 的模板类，允许用户定义一个模板类型，该类型用于对中的两个值。以下函数应能正常工作：
int main()
{
    Pair1<int> p1 { 5, 8 };
    std::cout << "Pair: " << p1.first() << ' ' << p1.second() << '\n';

    const Pair1<double> p2 { 2.3, 4.5 };
    std::cout << "Pair: " << p2.first() << ' ' << p2.second() << '\n';

    return 0;
}
and print:  并打印：

Pair: 5 8
Pair: 2.3 4.5
*/

#include <iostream>

template <typename T>
class Pair1
{
private:
    T m_x{};
    T m_y{};

public:
    Pair1(const T &x, const T &y)
        : m_x{x}, m_y{y}
    {
    }

    T &first() { return m_x; }
    T &second() { return m_y; }
    const T &first() const { return m_x; }
    const T &second() const { return m_y; }
};

int main()
{
    Pair1<int> p1{5, 8};
    std::cout << "Pair: " << p1.first() << ' ' << p1.second() << '\n';

    const Pair1<double> p2{2.3, 4.5};
    std::cout << "Pair: " << p2.first() << ' ' << p2.second() << '\n';

    return 0;
}

/*
Write a Pair class that allows you to specify separate types for each of the two values in the pair.
编写一个 Pair 类，允许你为对中的两个值分别指定不同的类型。
Note: We’re naming this class differently from the previous one because C++ does not currently allow you to “overload” classes that differ only in the number or type of template parameters.
注意：我们给这个类取了与上一个不同的名称，因为 C++ 目前不允许你“重载”仅在模板参数数量或类型上有所不同的类。
*/
#include <iostream>

template <typename T, typename S>
class Pair
{
private:
    T m_x;
    S m_y;

public:
    Pair(const T &x, const S &y)
        : m_x{x}, m_y{y}
    {
    }

    T &first() { return m_x; }
    S &second() { return m_y; }
    const T &first() const { return m_x; }
    const S &second() const { return m_y; }
};

int main()
{
    Pair<int, double> p1{5, 6.7};
    std::cout << "Pair: " << p1.first() << ' ' << p1.second() << '\n';

    const Pair<double, int> p2{2.3, 4};
    std::cout << "Pair: " << p2.first() << ' ' << p2.second() << '\n';

    return 0;
}

/*
A string-value pair is a special type of pair where the first value is always a string type, and the second value can be any type. Write a template class named StringValuePair that inherits from a partially specialized Pair class (using std::string as the first type, and allowing the user to specify the second type).
字符串值对是一种特殊的对，其中第一个值始终是字符串类型，第二个值可以是任意类型。编写一个名为 `StringValuePair` 的模板类，该类继承自部分特化的 `Pair` 类（使用 `std::string` 作为第一个类型，并允许用户指定第二个类型）。
The following program should run:
以下程序应能运行：

int main()
{
    StringValuePair<int> svp { "Hello", 5 };
    std::cout << "Pair: " << svp.first() << ' ' << svp.second() << '\n';

    return 0;
}
*/

#include <iostream>
#include <string>
#include <string_view>

template <typename T, typename S>
class Pair
{
private:
    T m_x{};
    S m_y{};

public:
    Pair(const T &x, const S &y)
        : m_x{x}, m_y{y}
    {
    }

    T &first() { return m_x; }
    S &second() { return m_y; }
    const T &first() const { return m_x; }
    const S &second() const { return m_y; }
};

template <typename S>
class StringValuePair : public Pair<std::string, S>
{
public:
    StringValuePair(std::string_view key, const S &value)
        // a std::string_view won't implicitly convert to a std::string, we must be explicit
        : Pair<std::string, S>{static_cast<std::string>(key), value}
    {
    }
};

int main()
{
    StringValuePair<int> svp{"Hello", 5};
    std::cout << "Pair: " << svp.first() << ' ' << svp.second() << '\n';

    return 0;
}