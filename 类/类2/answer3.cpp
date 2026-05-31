#include <iostream>

class Fraction
{
private:
    int m_numerator{0};
    int m_denominator{1};

public:
    explicit Fraction(int numerator = 0, int denominator = 1)
        : m_numerator{numerator}, m_denominator{denominator}
    {
    }

    void getFraction()
    {
        std::cout << "Enter a value for numerator: ";
        std::cin >> m_numerator; // this is a member function, so we can access members directly
        std::cout << "Enter a value for denominator: ";
        std::cin >> m_denominator;
        std::cout << '\n';
    }

    Fraction multiply(const Fraction &f) const
    {

        return Fraction{m_numerator * f.m_numerator, m_denominator * f.m_denominator};
        // return {m_numerator * f.m_numerator, m_denominator * f.m_denominator};有问题，不能隐式转换
        /*
  answer3.cpp: In member function 'Fraction Fraction::multiply(const Fraction&) const':
answer3.cpp:26:77: error: converting to 'Fraction' from initializer list would use explicit constructor 'Fraction::Fraction(int,
int)
   26 |         return {m_numerator * f.m_numerator, m_denominator * f.m_denominator};
      |                                                                             ^
answer3.cpp:10:14: note: 'Fraction::Fraction(int, int)' declared here
   10 |     explicit Fraction(int numerator = 0, int denominator = 1)
        */
        void printFraction() const
        {
            std::cout << m_numerator << '/' << m_denominator << '\n';
        }
    };

    int main()
    {
        Fraction f1{};
        f1.getFraction();

        Fraction f2{};
        f2.getFraction();

        std::cout << "Your fractions multiplied together: ";

        f1.multiply(f2).printFraction();

        return 0;
    }