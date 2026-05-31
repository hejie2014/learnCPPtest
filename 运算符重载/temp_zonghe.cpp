#include <iostream>
#include <limits>
#include <numeric>

class Fraction
{
private:
    int m_numerator{0};
    int m_denominator{1};

public:
    Fraction(int numerator = 0, int denominator = 1)
        : m_numerator{numerator}, m_denominator{denominator}
    {
        reduce();
    }

    void reduce()
    {
        int gcd{std::gcd(m_numerator, m_denominator)};

        if (gcd)
        {
            m_numerator /= gcd;
            m_denominator /= gcd;
        }
    }

    friend std::ostream &operator<<(std::ostream &out, const Fraction &f);
    friend std::istream &operator>>(std::istream &in, Fraction &f);
};

std::ostream &operator<<(std::ostream &out, const Fraction &f)
{
    out << f.m_numerator << '/' << f.m_denominator;
    return out;
}

std::istream &operator>>(std::istream &in, Fraction &f)
{
    int numerator{};
    int denominator{};
    char slash{};

    in >> numerator >> slash >> denominator;

    // 检查格式
    if (!in || slash != '/' || denominator == 0)
    {
        in.setstate(std::ios_base::failbit);
        return in;
    }

    f = Fraction{numerator, denominator};

    return in;
}

void clearInput()
{
    std::cin.clear();

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n');
}

Fraction getFraction()
{
    while (true)
    {
        std::cout << "Enter fraction (a/b) or q to quit: ";

        Fraction f{};

        if (std::cin >> f)
        {
            clearInput(); // 清掉多余字符
            return f;
        }

        // 检查是否用户输入 q
        if (std::cin.peek() == 'q')
        {
            std::exit(0);
        }

        std::cout << "Invalid input. Try again.\n";

        clearInput();
    }
}

int main()
{
    Fraction f1{getFraction()};
    Fraction f2{getFraction()};

    std::cout << "You entered: "
              << f1
              << " and "
              << f2
              << '\n';

    return 0;
}