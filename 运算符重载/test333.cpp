#include <iostream>
#include <limits>
#include <numeric> // for std::gcd
#include <string>  // 新增：用于读取失败的输入
#include <cstdlib> // 新增：用于 std::exit() 退出程序

class Fraction
{
private:
    int m_numerator{0};
    int m_denominator{1};

public:
    Fraction(int numerator = 0, int denominator = 1) : m_numerator{numerator}, m_denominator{denominator}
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

    friend Fraction operator*(const Fraction &f1, const Fraction &f2);
    friend Fraction operator*(const Fraction &f1, int value);
    friend Fraction operator*(int value, const Fraction &f1);
    friend std::ostream &operator<<(std::ostream &out, const Fraction &f1);
    friend std::istream &operator>>(std::istream &in, Fraction &f1);

    void print() const
    {
        std::cout << m_numerator << '/' << m_denominator << '\n';
    }
};

Fraction operator*(const Fraction &f1, const Fraction &f2)
{
    return Fraction{f1.m_numerator * f2.m_numerator, f1.m_denominator * f2.m_denominator};
}

Fraction operator*(const Fraction &f1, int value)
{
    return Fraction{f1.m_numerator * value, f1.m_denominator};
}

Fraction operator*(int value, const Fraction &f1)
{
    return Fraction{f1.m_numerator * value, f1.m_denominator};
}

std::ostream &operator<<(std::ostream &out, const Fraction &f1)
{
    out << f1.m_numerator << '/' << f1.m_denominator;
    return out;
}

// 修改点 1：严格校验操作符和分母
std::istream &operator>>(std::istream &in, Fraction &f1)
{
    int numerator{};
    char separator{};
    int denominator{};

    // 尝试提取 数字 字符 数字
    in >> numerator >> separator >> denominator;

    // 如果中间的字符不是 '/'，设置流状态为失败
    if (separator != '/')
        in.setstate(std::ios_base::failbit);

    // 如果分母为 0，设置流状态为失败
    if (denominator == 0)
        in.setstate(std::ios_base::failbit);

    // 如果流没有失败，说明格式完全合法，赋值给对象
    if (in)
        f1 = Fraction{numerator, denominator};

    return in;
}

// 修改点 2：封装获取输入的函数，带错误重试和退出机制
Fraction getFraction(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt;
        Fraction f{};
        std::cin >> f;

        // 如果输入成功，并且格式完美
        if (std::cin)
        {
            // 清理缓冲区中多余的字符（比如敲击的回车），防止影响下一次输入
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return f;
        }

        // 如果程序走到这里，说明输入失败了（可能是输入了乱码、输错了符号、或者分母为0）
        std::cin.clear(); // 清除 cin 的失败状态标志位（非常重要！）

        std::string bad_input;

        std::getline(std::cin, bad_input); // 把卡在缓冲区里的乱码读出来
        std::cout << "--> Bad input: '" << bad_input << "'\n";
        // 检查用户是不是想退出
        if (bad_input == "q" || bad_input == "Q" || bad_input == "quit")
        {
            std::cout << "Exiting program...\n";
            std::exit(0); // 彻底结束程序
        }

        // 否则，提示用户重新输入
        std::cout << "--> Invalid input! You must use '/' as the operator and denominator cannot be 0.\n";
        std::cout << "--> Please try again, or enter 'q' to quit.\n\n";
    }
}

int main()
{
    // 调用封装好的函数，无需在 main 中写死循环
    Fraction f1 = getFraction("Enter fraction 1 (e.g. 1/2, or 'q' to quit): ");
    Fraction f2 = getFraction("Enter fraction 2 (e.g. 3/4, or 'q' to quit): ");

    std::cout << f1 << " * " << f2 << " is " << f1 * f2 << '\n';

    return 0;
}