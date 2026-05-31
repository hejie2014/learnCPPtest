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
    Fraction(const Fraction &fraction)
        : m_numerator{fraction.m_numerator}, m_denominator{fraction.m_denominator}
    {
        std::cout << "Copy constructor called\n";
    }

    void print() const
    {
        std::cout << "Fraction(" << m_numerator << ", " << m_denominator << ")\n";
    }
};

void printFraction(Fraction f) // f is pass by value
{
    f.print();
}

Fraction generateFraction(int n, int d)
{
    Fraction f{n, d};
    return f;
}

int main()
{ // 1.会创建一个临时 Fraction 对象，并使用拷贝构造函数进行初始化
    // 2.由于这个临时对象用于初始化 Fraction f2 ，因此会再次调用拷贝构造函数，将临时对象复制到 f2 中
    //  3.而当 f2 被传递给 printFraction() 时，拷贝构造函数会被第三次调用。
    Fraction f2{generateFraction(1, 2)}; // Fraction is returned using copy constructor

    printFraction(f2); // f2 is copied into the function parameter using copy constructor

    return 0;
}
/*
当 generateFraction 将 Fraction 返回给 main 时，会创建一个临时 Fraction 对象，并使用拷贝构造函数进行初始化。
由于这个临时对象用于初始化 Fraction f2 ，因此会再次调用拷贝构造函数，将临时对象复制到 f2 中。
而当 f2 被传递给 printFraction() 时，拷贝构造函数会被第三次调用。
Copy constructor called
Copy constructor called
Copy constructor called
Fraction(1, 2)
*/