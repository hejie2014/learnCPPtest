#include <iostream>

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents) : m_cents{cents} {}

    // Overload -Cents as a member function
    Cents operator-() const;

    int getCents() const { return m_cents; }
};

// note: this function is a member function!
Cents Cents::operator-() const
{
    return -m_cents; // since return type is a Cents, this does an implicit conversion from int to Cents using the Cents(int) constructor
}

int main()
{
    const Cents nickle{5};
    std::cout << "A nickle of debt is worth " << (-nickle).getCents() << " cents\n";

    return 0;
}
/*
这应该很直接。我们重载的负号运算符（-）是一个作为成员函数实现的一元运算符，因此它不接受参数（它作用于 *this 对象）。它返回一个 Cents 对象，该对象是原始 Cents 值的相反数。由于 operator- 不会修改 Cents 对象，我们可以（并且应该）将其设为 const 函数（这样它就可以在 const Cents 对象上调用）。

Note that there’s no confusion between the negative operator- and the minus operator- since they have a different number of parameters.
请注意，负号运算符-和减号运算符-之间没有混淆，因为它们具有不同数量的参数。
*/

//
#include <iostream>

class Point
{
private:
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Point(double x = 0.0, double y = 0.0, double z = 0.0) : m_x{x}, m_y{y}, m_z{z}
    {
    }

    // Convert a Point into its negative equivalent
    Point operator-() const;

    // Return true if the point is set at the origin
    bool operator!() const;

    double getX() const { return m_x; }
    double getY() const { return m_y; }
    double getZ() const { return m_z; }
};

// Convert a Point into its negative equivalent
Point Point::operator-() const
{
    return {-m_x, -m_y, -m_z};
}

// Return true if the point is set at the origin, false otherwise
bool Point::operator!() const
{
    return (m_x == 0.0 && m_y == 0.0 && m_z == 0.0);
}

int main()
{
    Point point{}; // use default constructor to set to (0.0, 0.0, 0.0)

    if (!point)
        std::cout << "point is set at the origin.\n";
    else
        std::cout << "point is not set at the origin.\n";

    return 0;
}