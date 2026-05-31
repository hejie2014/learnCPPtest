/**
 * @file 类类型转换示例代码
 * @brief 演示了C++中用户自定义类型的隐式转换，包括类到基本类型的转换以及类到类的转换
 */

#include <iostream>

/**
 * @class Cents
 * @brief 表示“分”的类，包含一个整型成员变量，并支持向int的隐式类型转换
 */
class Cents
{
private:
    int m_cents{}; // 存储分的数量，使用大括号初始化为0

public:
    /**
     * @brief 构造函数
     * @param cents 初始化的分数，默认值为0
     */
    Cents(int cents = 0)
        : m_cents{cents}
    {
    }

    // 重载int类型转换运算符，允许Cents对象隐式转换为int类型
    operator int() const { return m_cents; }

    // 获取分的数量
    int getCents() const { return m_cents; }

    // 设置分的数量
    void setCents(int cents) { m_cents = cents; }
};

/**
 * @class Dollars
 * @brief 表示“元”的类，包含一个整型成员变量，并支持向Cents类的隐式类型转换
 */
class Dollars
{
private:
    int m_dollars{}; // 存储元的数量，使用大括号初始化为0

public:
    /**
     * @brief 构造函数
     * @param dollars 初始化的元数，默认值为0
     */
    Dollars(int dollars = 0)
        : m_dollars{dollars}
    {
    }

    // 允许将Dollars对象隐式转换为Cents对象
    // 转换规则：1元 = 100分
    operator Cents() const { return Cents{m_dollars * 100}; }
};

/**
 * @brief 打印分的函数
 * @param cents 接收一个Cents对象（或可隐式转换为Cents的对象）
 */
void printCents(Cents cents)
{
    // cents对象在这里会被隐式转换为int类型，然后输出对应的整数值
    std::cout << cents;
}

int main()
{
    Dollars dollars{9}; // 实例化一个Dollars对象，表示9元

    // 调用printCents时，dollars会通过Dollars::operator Cents()隐式转换为Cents对象
    /*
     // 关键转换链：
    // 1. printCents 期望 Cents 参数，但传入的是 Dollars 对象。
    //    编译器发现 Dollars 有 operator Cents()，于是隐式调用它，
    //    将 9 美元转换为 900 美分的 Cents 临时对象。
    // 2. 在 printCents 内部输出 cents 时，编译器发现 Cents 有 operator int()，
    //    于是将 Cents 隐式转换为 int，最终输出整数 900。
    */
    printCents(dollars);

    std::cout << '\n'; // 输出换行符

    return 0;
}
