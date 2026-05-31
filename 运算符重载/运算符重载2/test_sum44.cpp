/*
Step #5  > 步骤 #5

Overload operator==, operator>>, operator- (unary), and operator+ (binary).
重载 operator== 、 operator>> 、 operator- （一元运算符）和 operator+ （二元运算符）。

#include <cassert>
#include <iostream>

int main()
{
    assert(FixedPoint2{ 0.75 } == FixedPoint2{ 0.75 });    // Test equality true
    assert(!(FixedPoint2{ 0.75 } == FixedPoint2{ 0.76 })); // Test equality false

    // Test additional cases -- h/t to reader Sharjeel Safdar for these test cases
    assert(FixedPoint2{ 0.75 } + FixedPoint2{ 1.23 } == FixedPoint2{ 1.98 });    // both positive, no decimal overflow
    assert(FixedPoint2{ 0.75 } + FixedPoint2{ 1.50 } == FixedPoint2{ 2.25 });    // both positive, with decimal overflow
    assert(FixedPoint2{ -0.75 } + FixedPoint2{ -1.23 } == FixedPoint2{ -1.98 }); // both negative, no decimal overflow
    assert(FixedPoint2{ -0.75 } + FixedPoint2{ -1.50 } == FixedPoint2{ -2.25 }); // both negative, with decimal overflow
    assert(FixedPoint2{ 0.75 } + FixedPoint2{ -1.23 } == FixedPoint2{ -0.48 });  // second negative, no decimal overflow
    assert(FixedPoint2{ 0.75 } + FixedPoint2{ -1.50 } == FixedPoint2{ -0.75 });  // second negative, possible decimal overflow
    assert(FixedPoint2{ -0.75 } + FixedPoint2{ 1.23 } == FixedPoint2{ 0.48 });   // first negative, no decimal overflow
    assert(FixedPoint2{ -0.75 } + FixedPoint2{ 1.50 } == FixedPoint2{ 0.75 });   // first negative, possible decimal overflow

    FixedPoint2 a{ -0.48 };
    assert(static_cast<double>(a) == -0.48);
    assert(static_cast<double>(-a) == 0.48);

    std::cout << "Enter a number: "; // enter 5.678
    std::cin >> a;
    std::cout << "You entered: " << a << '\n';
    assert(static_cast<double>(a) == 5.68);

    return 0;
}
*/

#include <cassert>
#include <cstdint> // for fixed width integers
#include <iostream>

class FixedPoint2
{
private:
    // 存储定点数的整数部分
    std::int16_t m_base{};   // here's our non-fractional part
                             // 存储定点数的小数部分
    std::int8_t m_decimal{}; // here's our factional part

public:
    FixedPoint2(std::int16_t base = 0, std::int8_t decimal = 0)
        : m_base{base}, m_decimal{decimal}
    {
        // If either (or both) of the non-fractional and fractional part of the number are negative, the number should be treated as negative
        // 如果数字的非小数部分和/或小数部分为负数，则该数字应被视为负数
        // 确保小数部分与整数部分同时为负数
        if (m_base < 0 || m_decimal < 0)
        {
            // Make sure base is negative
            // 1.小数部分为负数时，整数部分也取负数
            if (m_base > 0)
                m_base = -m_base;
            // Make sure decimal is negative
            // 2.整数部分为负数时，小数部分也取负数
            if (m_decimal > 0)
                m_decimal = -m_decimal;
        }
        // If decimal is out of bounds (in either direction),
        // adjust the decimal so it's in bounds,
        // and adjust base to account for the number of units removed from the decimal
        // h/t to reader David Pinheiro for simplifying this
        // 如果小数部分超出范围（无论正负），调整小数部分使其在范围内，
        /*
        1. m_decimal / 100===>求出溢出的部分
        2.  m_decimal % 100===>求出剩余的部分
        溢出就要联想到取余操作(大小与溢出决定)
        */
        m_base += m_decimal / 100;   // integer division
        m_decimal = m_decimal % 100; // integer remainder
    }

    // We'll delegate to the prior constructor so we don't have to duplicate the negative number and overflow handling logic
    // 提示：你可以使用 std::round() 函数（包含在头文件 <cmath> 中）对数字（小数点左侧部分）进行四舍五入，并使用 std::trunc() 函数对数字进行向下取整（向零方向）。
    FixedPoint2(double d) : FixedPoint2(
                                // 获取整数部分
                                static_cast<std::int16_t>(std::trunc(d)),
                                // 106.9978 ===> 106.9978 * 100 = 10699.78  ===> 10700 - 10600 = 100
                                static_cast<std::int8_t>(std::round(d * 100) - std::trunc(d) * 100))
    {
    }

    // 显示转换运算符；将定点数类转换为 double 类型
    explicit operator double() const
    {
        return m_base + (static_cast<double>(m_decimal) / 100);
    }
    friend bool testDecimal(const FixedPoint2 &fp); // 声明友元函数

    // 重载相等运算符
    friend bool operator==(const FixedPoint2 &fp1, const FixedPoint2 &fp2)
    {
        // 判断整数部分和小数部分是否相等
        return fp1.m_base == fp2.m_base && fp1.m_decimal == fp2.m_decimal;
    }

    // 重载负号运算符
    FixedPoint2 operator-() const
    {
        // Cast to double, make the double negative, then convert back to FixedPoint2
        // h/t to reader EmtyC for this version
        // 将定点数转换为 double 类型，然后将其转换为负数，最后将其转换回 FixedPoint2
        return FixedPoint2{-static_cast<double>(*this)};
    }
};

// This doesn't require access to the internals of the class, so it can be defined outside the class
// 输出运算符重载
std::ostream &operator<<(std::ostream &out, const FixedPoint2 &fp)
{
    // static_cast<double> 显示将定点数转换为 double 类型
    out << static_cast<double>(fp);
    return out;
}
// 输入运算符重载
std::istream &operator>>(std::istream &in, FixedPoint2 &fp)
{
    double d{};
    in >> d;
    // 将 double 类型转换为定点数类型;在进行赋值操作时，会调用构造函数
    fp = FixedPoint2{d};

    return in;
}

// 重载加号运算符
FixedPoint2 operator+(const FixedPoint2 &fp1, const FixedPoint2 &fp2)
{
    // 将两个定点数转换为 double 类型，然后相加，最后将结果转换回 FixedPoint2
    // 通过利用双重转换将两个 FixedPoint2 相加，将结果相加，再转换回 FixedPoint2 。这样可以优雅地处理溢出的十进制数。
    return FixedPoint2{static_cast<double>(fp1) + static_cast<double>(fp2)};
}

// You will need to make testDecimal a friend of FixedPoint2
// so the function can access the private members of FixedPoint2
bool testDecimal(const FixedPoint2 &fp)
{
    // 通过fp.m_base >= 0判断整数部分是否大于等于0；因为两者的符号一致；
    if (fp.m_base >= 0)
        return fp.m_decimal >= 0 && fp.m_decimal < 100;
    else
        return fp.m_decimal <= 0 && fp.m_decimal > -100;
}

int main()
{
    FixedPoint2 a{34, 56};
    std::cout << a << '\n';
    std::cout << static_cast<double>(a) << '\n';
    assert(static_cast<double>(a) == 34.56);

    FixedPoint2 b{-2, 8};
    assert(static_cast<double>(b) == -2.08);

    FixedPoint2 c{2, -8};
    assert(static_cast<double>(c) == -2.08);

    FixedPoint2 d{-2, -8};
    assert(static_cast<double>(d) == -2.08);

    FixedPoint2 e{0, -5};
    assert(static_cast<double>(e) == -0.05);

    FixedPoint2 f{0, 10};
    assert(static_cast<double>(f) == 0.1);

    return 0;
}