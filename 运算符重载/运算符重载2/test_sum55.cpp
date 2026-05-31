#include <cassert>
#include <cstdint> // 用于固定宽度整数类型（int16_t, int8_t）
#include <iostream>

class FixedPoint2
{
private:
    // 存储定点数的整数部分，使用16位有符号整数
    std::int16_t m_base{};
    // 存储定点数的小数部分（百分位），使用8位有符号整数，范围 -99..99
    std::int8_t m_decimal{};

public:
    // 主构造函数：接受整数部分和小数部分
    // 默认值为0，允许无参构造
    FixedPoint2(std::int16_t base = 0, std::int8_t decimal = 0)
        : m_base{base}, m_decimal{decimal}
    {
        // ---- 符号一致性处理 ----
        // 规则：如果整数部分或小数部分任何一个为负，整个数字应视为负数。
        // 因此需要确保两部分符号一致（同时为负或同时非负）。
        if (m_base < 0 || m_decimal < 0)
        {
            // 如果整数部分为正，但小数部分为负，将整数部分也改为负
            if (m_base > 0)
                m_base = -m_base;
            // 如果小数部分为正，但整数部分为负，将小数部分也改为负
            if (m_decimal > 0)
                m_decimal = -m_decimal;
        }

        // ---- 小数部分范围调整 ----
        // 小数部分只保留最后两位（百分位），其余进位到整数部分。
        // 例如：decimal = 123 => m_decimal = 23, m_base += 1
        //       decimal = -123 => m_decimal = -23, m_base -= 1
        // 整数除法：m_decimal / 100 得到进位值（向零取整）
        m_base += m_decimal / 100;   // 整数除法，自动截断
        m_decimal = m_decimal % 100; // 取余，得到 -99..99 之间的值
        /*
        这是类中最核心的逻辑，负责对输入的数据进行标准化（Normalization）：
● 符号统一逻辑：在这个类的设计中，如果输入了 FixedPoint2(-2, 8)，它的本意不是 $-2 + 0.08 = -1.92$，而是 $-2.08$。因此，只要整数或小数有一个是负数，整个数字就应该是负数。代码通过 if (m_base < 0 || m_decimal < 0) 判断，并将正的那一部分强制翻转为负数，保证 m_base 和 m_decimal 符号一致。
● 进位/溢出逻辑：如果输入的小数部分超过了 99 或小于 -99（例如 FixedPoint2(1, 150)）。
  ○ m_base += m_decimal / 100;：算出溢出了多少个 100，加到整数部分（150 / 100 = 1，整数部分加 1）。
  ○ m_decimal = m_decimal % 100;：剩下的小数部分就是对 100 取余（150 % 100 = 50）。最终变成 (2, 50)。
        */
    }

    // 从 double 构造的构造函数，委托给主构造函数以避免重复符号与进位处理逻辑
    // 参数 d 为浮点数，例如 34.56 或 -2.08
    FixedPoint2(double d) : FixedPoint2(
                                // 整数部分：使用 std::trunc 向零取整
                                static_cast<std::int16_t>(std::trunc(d)),
                                // 小数部分计算：
                                // 1. std::round(d * 100) 将原始数值放大100倍并四舍五入到最接近的整数，
                                //    避免了浮点数精度问题（如 0.1 * 100 可能是 9.9999）
                                // 2. 减去 std::trunc(d) * 100 就是减去整数部分对应的百分值，
                                //    最终得到精确的百分位数值（带符号）。
                                /*
                                ● 这是一个委托构造函数，它提取 double 的整数和小数部分，然后交给上面那个核心构造函数去处理。
                    ● std::trunc(d)：直接砍掉小数部分，保留整数（如 106.9978 变成 106）。
                    ● 提取小数的巧妙算法：std::round(d * 100) 将数字放大 100 倍并四舍五入（10699.78 -> 10700）。然后减去整数放大 100 倍的值（10700 - 10600 = 100）。
                    ● 此时传入核心构造函数的是 (106, 100)，核心构造函数会自动进位，变成 (107, 0)。
                                */
                                static_cast<std::int8_t>(std::round(d * 100) - std::trunc(d) * 100))
    {
    }

    // 显式类型转换运算符：将 FixedPoint2 转换为 double
    // 使用 explicit 防止意外的隐式转换，需要 static_cast<double>(obj) 显式调用
    explicit operator double() const
    {
        // 整数部分 + 小数部分 / 100.0
        return m_base + (static_cast<double>(m_decimal) / 100);
    }

    // 友元函数声明：允许 testDecimal 访问私有成员
    friend bool testDecimal(const FixedPoint2 &fp);

    // 重载相等运算符 ==
    friend bool operator==(const FixedPoint2 &fp1, const FixedPoint2 &fp2)
    {
        // 相等要求整数部分与小数部分分别完全相等
        return fp1.m_base == fp2.m_base && fp1.m_decimal == fp2.m_decimal;
    }

    // 重载一元负号运算符，返回相反数
    FixedPoint2 operator-() const
    {
        // 利用 double 转换，取负后重新构造 FixedPoint2
        // 这样能复用构造函数中的符号和进位处理逻辑
        return FixedPoint2{-static_cast<double>(*this)};
    }
};
/*

*/
// 纯整数取反，极其高效！
FixedPoint2 operator-() const
{
    // 直接对两个整型成员取反，无需转 double
    return FixedPoint2{
        static_cast<std::int16_t>(-m_base),
        static_cast<std::int8_t>(-m_decimal)};
}
// 流输出运算符重载
// 不需要访问类的私有成员，因此定义为普通函数
std::ostream &operator<<(std::ostream &out, const FixedPoint2 &fp)
{
    // 显式转换为 double 后输出，保证格式正确
    out << static_cast<double>(fp);
    return out;
}
/*
优化 4：输入流的容错处理
operator>> 在读取失败（比如用户输入了字母）时，如果不做检查，会导致传入垃圾值。建议增加流状态检查：
std::istream& operator>>(std::istream& in, FixedPoint2& fp)
{
    double d{};
    if (in >> d) // 只有读取成功才赋值
    {
        fp = FixedPoint2{ d };
    }
    return in;
}
*/

// 流输入运算符重载
std::istream &operator>>(std::istream &in, FixedPoint2 &fp)
{
    double d{};
    in >> d;
    // 利用从 double 转换的构造函数，将读入的浮点数转为 FixedPoint2 再赋值
    fp = FixedPoint2{d};
    return in;
}

// 重载加法运算符 +
FixedPoint2 operator+(const FixedPoint2 &fp1, const FixedPoint2 &fp2)
{
    // 将两个定点数转换为 double 相加，再构造回 FixedPoint2
    // 利用 double 的运算和构造函数自动处理小数溢出和符号
    return FixedPoint2{static_cast<double>(fp1) + static_cast<double>(fp2)};
}
/*
这是目前代码最大的问题。 定点数类存在的一个核心意义就是避免使用低效且有精度问题的浮点数 (double) 进行运算。把定点数转成 double 加减完再转回来，完全违背了定点数的设计初衷，而且性能极差。
由于我们已经写了一个无比强大的核心构造函数（能自动处理进位和符号），我们完全可以直接进行纯整数运算：

*/
// 纯整数加法，极其高效！
FixedPoint2 operator+(const FixedPoint2 &fp1, const FixedPoint2 &fp2)
{
    // 直接把整数部分相加，小数部分相加
    // 把结果交给核心构造函数，它会自动处理进位（比如 50 + 60 = 110，会自动进位给 base）
    return FixedPoint2{
        static_cast<std::int16_t>(fp1.m_base + fp2.m_base),
        static_cast<std::int8_t>(fp1.m_decimal + fp2.m_decimal)};
}

// 测试小数部分是否在合法范围内且与整数部分符号一致
// 需要访问私有成员，因此声明为友元

/*
优化 3：友元函数的参数传递 (小对象按值传递)
testDecimal 函数接收 const FixedPoint2 &fp。
FixedPoint2 类内部只有 16位 + 8位 = 3字节（加上内存对齐可能是 4 字节）。在 C++ 中，对于小于或等于指针大小（通常是 8 字节）的对象，按值传递（Pass by value）比按常量引用传递（Pass by const reference）更高效，因为引用底层是指针，会多一次内存寻址。
// 建议改为按值传递
bool testDecimal(FixedPoint2 fp)
同理，operator== 和 operator+ 的参数也可以改为按值传递。
*/
bool testDecimal(const FixedPoint2 &fp)
{
    if (fp.m_base >= 0)
        // 非负数：小数部分应在 [0, 99] 之间
        return fp.m_decimal >= 0 && fp.m_decimal < 100;
    else
        // 负数：小数部分应在 [-99, 0] 之间
        return fp.m_decimal <= 0 && fp.m_decimal > -100;
}

int main()
{
    // 测试用整数组件构造
    FixedPoint2 a{34, 56};
    std::cout << a << '\n';                      // 应输出 34.56
    std::cout << static_cast<double>(a) << '\n'; // 应输出 34.56
    assert(static_cast<double>(a) == 34.56);

    // 测试负数的符号一致性：(-2, 8) 应解释为 -2.08
    FixedPoint2 b{-2, 8};
    assert(static_cast<double>(b) == -2.08);

    // 测试 (2, -8) 也应解释为 -2.08
    FixedPoint2 c{2, -8};
    assert(static_cast<double>(c) == -2.08);

    // 测试两者都为负的情况
    FixedPoint2 d{-2, -8};
    assert(static_cast<double>(d) == -2.08);

    // 测试只有小数部分为负，整数部分为0：-0.05
    FixedPoint2 e{0, -5};
    assert(static_cast<double>(e) == -0.05);

    // 测试 0.10 的表示
    FixedPoint2 f{0, 10};
    assert(static_cast<double>(f) == 0.1);

    return 0;
}

int main()
{
    // 测试相等运算符：两个相同的 FixedPoint2 应相等
    assert(FixedPoint2{0.75} == FixedPoint2{0.75}); // 相等性为真
    // 测试相等运算符：不同值的对象应不相等
    assert(!(FixedPoint2{0.75} == FixedPoint2{0.76})); // 相等性为假

    // 以下测试加法运算符的各种场景
    // 感谢读者 Sharjeel Safdar 提供这些测试用例

    // 两个正数相加，无小数溢出：0.75 + 1.23 = 1.98
    assert(FixedPoint2{0.75} + FixedPoint2{1.23} == FixedPoint2{1.98});
    // 两个正数相加，发生小数溢出：0.75 + 1.50 = 2.25（百分位满100进1）
    assert(FixedPoint2{0.75} + FixedPoint2{1.50} == FixedPoint2{2.25});
    // 两个负数相加，无小数溢出：-0.75 + -1.23 = -1.98
    assert(FixedPoint2{-0.75} + FixedPoint2{-1.23} == FixedPoint2{-1.98});
    // 两个负数相加，发生小数溢出：-0.75 + -1.50 = -2.25
    assert(FixedPoint2{-0.75} + FixedPoint2{-1.50} == FixedPoint2{-2.25});
    // 一正一负，第二个为负，无小数溢出：0.75 + (-1.23) = -0.48
    assert(FixedPoint2{0.75} + FixedPoint2{-1.23} == FixedPoint2{-0.48});
    // 一正一负，第二个为负，可能有小数溢出：0.75 + (-1.50) = -0.75
    assert(FixedPoint2{0.75} + FixedPoint2{-1.50} == FixedPoint2{-0.75});
    // 一负一正，第一个为负，无小数溢出：-0.75 + 1.23 = 0.48
    assert(FixedPoint2{-0.75} + FixedPoint2{1.23} == FixedPoint2{0.48});
    // 一负一正，第一个为负，可能有小数溢出：-0.75 + 1.50 = 0.75
    assert(FixedPoint2{-0.75} + FixedPoint2{1.50} == FixedPoint2{0.75});

    // 测试负数值及取负运算符
    FixedPoint2 a{-0.48};
    // 检查转换为 double 是否正确
    assert(static_cast<double>(a) == -0.48);
    // 取负后应变为 0.48，并验证转换结果
    assert(static_cast<double>(-a) == 0.48);

    // 测试输入运算符及 double 构造的精度处理（四舍五入到两位小数）
    std::cout << "Enter a number: "; // 输入 5.678
    std::cin >> a;
    std::cout << "You entered: " << a << '\n';
    // 输入 5.678 应被四舍五入为 5.68（因为 double 构造函数内部使用了 std::round）
    assert(static_cast<double>(a) == 5.68);

    return 0;
}

// 输入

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