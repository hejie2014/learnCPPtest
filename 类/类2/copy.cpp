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
    }

    // Copy constructor
    // 拷贝构造函数的参数必须是一个对同类型的对象引用；否则
    Fraction(const Fraction &fraction)
        // Initialize our members using the corresponding member of the parameter
        : m_numerator{fraction.m_numerator}, m_denominator{fraction.m_denominator}
    {
        std::cout << "Copy constructor called\n"; // just to prove it works
    }

    void print() const
    {
        std::cout << "Fraction(" << m_numerator << ", " << m_denominator << ")\n";
    }
};

int main()
{
    Fraction f{5, 3};  // Calls Fraction(int, int) constructor
    Fraction fCopy{f}; // Calls Fraction(const Fraction&) copy constructor

    f.print();
    fCopy.print();
    /*
    Copy constructor called
    Fraction(5, 3)
    Fraction(5, 3)

    */
    return 0;
}