#include <cassert>
#include <iostream>

class Fraction
{
private:
    int m_numerator{0};
    int m_denominator{1};

public:
    // Default constructor
    Fraction(int numerator = 0, int denominator = 1)
        : m_numerator{numerator}, m_denominator{denominator}
    {
        assert(denominator != 0);
    }
    // 与其他构造函数和运算符一样，你可以通过将拷贝赋值运算符设为私有或使用 delete 关键字来阻止赋值操作：
    // Copy constructor
    Fraction(const Fraction &copy) = delete;

    // Overloaded assignment
    Fraction &operator=(const Fraction &fraction) = delete; // no copies through assignment!

    friend std::ostream &operator<<(std::ostream &out, const Fraction &f1);
};

std::ostream &operator<<(std::ostream &out, const Fraction &f1)
{
    out << f1.m_numerator << '/' << f1.m_denominator;
    return out;
}

int main()
{
    Fraction fiveThirds{5, 3};
    Fraction f;
    f = fiveThirds; // compile error, operator= has been deleted
    std::cout << f;

    return 0;
}
/*
temp3.cpp: In function 'int main()':
temp3.cpp:37:9: error: use of deleted function 'Fraction& Fraction::operator=(const Fraction&)'
   37 |     f = fiveThirds; // compile error, operator= has been deleted
      |         ^~~~~~~~~~
temp3.cpp:22:15: note: declared here
   22 |     Fraction &operator=(const Fraction &fraction) = delete; // no copies through assignment!
*/