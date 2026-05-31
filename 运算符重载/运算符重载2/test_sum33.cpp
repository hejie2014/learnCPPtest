/*
Question #4  问题 #4

Extra credit: This one is a little more tricky.
额外挑战：这道题稍微有点难度。

A floating point number is a number with a decimal where the number of digits after the decimal can be variable. A fixed point number is a number with a fractional component where the number of digits in the fractional portion is fixed.
浮点数是指带有小数点的数字，且小数点后的位数可以变化。定点数则是带有小数部分的数字，其小数部分的位数是固定的。

In this quiz, we’re going to write a class to implement a fixed point number with two fractional digits (e.g. 12.34, 3.00, or 1278.99). Assume that the range of the class should be -32768.99 to 32767.99, that the fractional component should hold any two digits, that we don’t want precision errors, and that we want to conserve space.
在这个小测验中，我们将编写一个类来实现一个具有两位小数的定点数（例如 12.34、3.00 或 1278.99）。假设该类的范围应为 -32768.99 到 32767.99，小数部分应能容纳任意两位数字，我们不希望出现精度误差，并且希望节省空间。
*/
/*
What type of member variable(s) do you think we should use to implement our fixed point number with 2 digits after the decimal? (Make sure you read the answer before proceeding with the next questions)
你认为我们应该使用哪种类型的成员变量来实现小数点后保留两位的定点数？（在继续回答下一个问题之前，请务必先阅读答案）

Hide Solution  隐藏解答

There are many different ways to implement a fixed point number. Because a fixed point number is essentially a subcase of a floating point number (where the number of digits after the decimal is fixed instead of variable), using a floating point number might seem like an obvious choice. But floating point numbers have precision issues. With a fixed number of decimal digits, we can reasonably enumerate all the possible fractional values (in our case, .00 to .99), so using a data type that has precision issues isn’t the best choice.
实现定点数有多种不同的方式。由于定点数本质上是浮点数的一种特殊情况（其小数位数固定而非可变），使用浮点数似乎是个显而易见的选择。但浮点数存在精度问题。当小数位数固定时，我们可以合理枚举所有可能的小数值（本例中为.00 到.99），因此使用存在精度问题的数据类型并非最佳选择。

A better solution would be to use a 16-bit signed integer to hold the non-fractional part of the number, and an 8-bit signed integer to hold the fractional component.
更好的解决方案是使用 16 位有符号整数来存储数字的非小数部分，并使用 8 位有符号整数来存储小数部分。
*/
// 相当于  int a = 12.34 * 100 取低两位作为小数部分，整数部分作为整数部分

/*
编写一个名为 FixedPoint2 的类，实现上一题推荐的解决方案。如果数字的非小数部分和/或小数部分为负数，则该数字应被视为负数。提供以下程序运行所需的重载运算符和构造函数。目前，无需担心小数部分超出范围（>99 或<-99）的问题。

#include <cassert>
#include <iostream>

int main()
{
    FixedPoint2 a{ 34, 56 };
    std::cout << a << '\n';
    std::cout << static_cast<double>(a) << '\n';
    assert(static_cast<double>(a) == 34.56);

    FixedPoint2 b{ -2, 8 };
    assert(static_cast<double>(b) == -2.08);

    FixedPoint2 c{ 2, -8 };
    assert(static_cast<double>(c) == -2.08);

    FixedPoint2 d{ -2, -8 };
    assert(static_cast<double>(d) == -2.08);

    FixedPoint2 e{ 0, -5 };
    assert(static_cast<double>(e) == -0.05);

    FixedPoint2 f{ 0, 10 };
    assert(static_cast<double>(f) == 0.1);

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
    }

    // 显示转换运算符；将定点数类转换为 double 类型
    explicit operator double() const
    {
        return m_base + (static_cast<double>(m_decimal) / 100);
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

/*
Now let’s handle the case where the fractional portion is out of bounds. We have two reasonable strategies here:
现在我们来处理小数部分超出范围的情况。这里有两种合理的策略：

Clamp the fraction portion (if >99, set to 99).
将小数部分限制在 99 以内（如果大于 99，则设为 99）。
Treat overflow as relevant (if >99, reduce by 100 and add 1 to base).
将溢出视为相关情况（若数值>99，则减去 100 并在基数上加 1）。
In this exercise, we’ll treat decimal overflow as relevant, as this will be useful in the next step.
在本练习中，我们将把十进制溢出视为相关问题，因为这在下一步中会很有用。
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

    // 显示转换运算符；将定点数类转换为 double 类型
    explicit operator double() const
    {
        return m_base + (static_cast<double>(m_decimal) / 100);
    }
    friend bool testDecimal(const FixedPoint2 &fp); // 声明友元函数
};

// This doesn't require access to the internals of the class, so it can be defined outside the class
// 输出运算符重载
std::ostream &operator<<(std::ostream &out, const FixedPoint2 &fp)
{
    // static_cast<double> 显示将定点数转换为 double 类型
    out << static_cast<double>(fp);
    return out;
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

/*
Now add a constructor that takes a double. The follow program should run:
现在添加一个接受 double 类型参数的构造函数。以下程序应能运行：
#include <cassert>
#include <iostream>

int main()
{
    FixedPoint2 a{ 0.01 };
    assert(static_cast<double>(a) == 0.01);

    FixedPoint2 b{ -0.01 };
    assert(static_cast<double>(b) == -0.01);

    FixedPoint2 c{ 1.9 }; // make sure we handle single digit decimal
    assert(static_cast<double>(c) == 1.9);

    FixedPoint2 d{ 5.01 }; // stored as 5.0099999... so we'll need to round this
    assert(static_cast<double>(d) == 5.01);

    FixedPoint2 e{ -5.01 }; // stored as -5.0099999... so we'll need to round this
    assert(static_cast<double>(e) == -5.01);

    // Handle case where the argument's decimal rounds to 100 (need to increase base by 1)
    FixedPoint2 f { 106.9978 }; // should be stored with base 107 and decimal 0
    assert(static_cast<double>(f) == 107.0);

    // Handle case where the argument's decimal rounds to -100 (need to decrease base by 1)
    FixedPoint2 g { -106.9978 }; // should be stored with base -107 and decimal 0
    assert(static_cast<double>(g) == -107.0);

    return 0;
}
    建议：这道题会有点棘手。请分三步完成。首先，处理双精度参数可直接表示的情况（上述变量 a 至 c ）。接着，更新代码以处理双精度参数存在舍入误差的情况（变量 d 和 e ）。变量 f 和 g 应通过上一步添加的溢出处理机制来解决。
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
};

// This doesn't require access to the internals of the class, so it can be defined outside the class
// 输出运算符重载
std::ostream &operator<<(std::ostream &out, const FixedPoint2 &fp)
{
    // static_cast<double> 显示将定点数转换为 double 类型
    out << static_cast<double>(fp);
    return out;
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
