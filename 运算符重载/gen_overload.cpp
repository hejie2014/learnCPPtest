#include <iostream>

class Cents
{
private:
    int m_cents{};

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    int getCents() const { return m_cents; }
};

// note: this function is not a member function nor a friend function!
Cents operator+(const Cents &c1, const Cents &c2)
{
    // use the Cents constructor and operator+(int, int)
    // we don't need direct access to private members here
    return Cents{c1.getCents() + c2.getCents()};
}

int main()
{
    Cents cents1{6};
    Cents cents2{8};
    Cents centsSum{cents1 + cents2};
    std::cout << "I have " << centsSum.getCents() << " cents.\n";

    return 0;
}
/*
由于普通函数和友元函数的工作方式几乎完全相同（它们只是对私有成员的访问权限不同），我们通常不会对它们进行区分。唯一的区别在于，类内部的友元函数声明同时也充当了函数原型。而使用普通函数版本时，你需要自行提供函数原型。
*/