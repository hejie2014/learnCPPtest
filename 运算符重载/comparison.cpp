// ============================================
// 示例 1：为 Car 类重载 == 和 != 运算符
// 演示如何比较两个自定义类的对象是否相等
// ============================================
#include <iostream>
#include <string>
#include <string_view>

// Car 类：表示一辆汽车，包含品牌和型号
class Car
{
private:
    std::string m_make;  // 品牌（如 Toyota）
    std::string m_model; // 型号（如 Corolla）

public:
    // 构造函数：使用 string_view 避免不必要的拷贝
    Car(std::string_view make, std::string_view model)
        : m_make{make}, m_model{model}
    {
    }

    // 声明友元函数，允许它们访问私有成员
    friend bool operator==(const Car &c1, const Car &c2);
    friend bool operator!=(const Car &c1, const Car &c2);
};

// 重载 == 运算符：当品牌和型号都相同时返回 true
bool operator==(const Car &c1, const Car &c2)
{
    return (c1.m_make == c2.m_make &&
            c1.m_model == c2.m_model);
}

// 重载 != 运算符：品牌或型号任一不同时返回 true
bool operator!=(const Car &c1, const Car &c2)
{
    return (c1.m_make != c2.m_make ||
            c1.m_model != c2.m_model);
}

int main()
{
    Car corolla{"Toyota", "Corolla"};
    Car camry{"Toyota", "Camry"};

    // 使用重载的 == 运算符比较两个 Car 对象
    if (corolla == camry)
        std::cout << "a Corolla and Camry are the same.\n";

    // 使用重载的 != 运算符比较两个 Car 对象
    if (corolla != camry)
        std::cout << "a Corolla and Camry are not the same.\n";

    return 0;
}

// ============================================
// 示例 2：为 Cents 类重载全部六个比较运算符
// 采用「分别定义」的方式，每个运算符独立实现
// ============================================
#include <iostream>

// Cents 类：表示美分（货币单位）
class Cents
{
private:
    int m_cents; // 美分数值

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    // 声明六个比较运算符为友元函数
    friend bool operator==(const Cents &c1, const Cents &c2);
    friend bool operator!=(const Cents &c1, const Cents &c2);

    friend bool operator<(const Cents &c1, const Cents &c2);
    friend bool operator>(const Cents &c1, const Cents &c2);

    friend bool operator<=(const Cents &c1, const Cents &c2);
    friend bool operator>=(const Cents &c1, const Cents &c2);
};

// 重载 ==：比较两个 Cents 是否相等
bool operator==(const Cents &c1, const Cents &c2)
{
    return c1.m_cents == c2.m_cents;
}

// 重载 !=：比较两个 Cents 是否不相等
bool operator!=(const Cents &c1, const Cents &c2)
{
    return c1.m_cents != c2.m_cents;
}

// 重载 >：判断左侧是否大于右侧
bool operator>(const Cents &c1, const Cents &c2)
{
    return c1.m_cents > c2.m_cents;
}

// 重载 <：判断左侧是否小于右侧
bool operator<(const Cents &c1, const Cents &c2)
{
    return c1.m_cents < c2.m_cents;
}

// 重载 <=：判断左侧是否小于等于右侧
bool operator<=(const Cents &c1, const Cents &c2)
{
    return c1.m_cents <= c2.m_cents;
}

// 重载 >=：判断左侧是否大于等于右侧
bool operator>=(const Cents &c1, const Cents &c2)
{
    return c1.m_cents >= c2.m_cents;
}

int main()
{
    Cents dime{10};  // 10 美分
    Cents nickel{5}; // 5 美分

    // 测试所有重载的比较运算符
    if (nickel > dime)
        std::cout << "a nickel is greater than a dime.\n";
    if (nickel >= dime)
        std::cout << "a nickel is greater than or equal to a dime.\n";
    if (nickel < dime)
        std::cout << "a dime is greater than a nickel.\n";
    if (nickel <= dime)
        std::cout << "a dime is greater than or equal to a nickel.\n";
    if (nickel == dime)
        std::cout << "a dime is equal to a nickel.\n";
    if (nickel != dime)
        std::cout << "a dime is not equal to a nickel.\n";

    return 0;
}
// ============================================
// 示例 3：为 Cents 类重载比较运算符（优化版）
// 采用「复用」模式：用已有运算符推导其他运算符
// 所有运算符内联定义在类中，更简洁高效
// ============================================
#include <iostream>

// Cents 类：表示美分（货币单位）
class Cents
{
private:
    int m_cents;

public:
    Cents(int cents)
        : m_cents{cents}
    {
    }

    // 核心运算符：== 和 < 直接比较数值
    friend bool operator==(const Cents &c1, const Cents &c2) { return c1.m_cents == c2.m_cents; }
    friend bool operator<(const Cents &c1, const Cents &c2) { return c1.m_cents < c2.m_cents; }

    // 派生运算符：通过已有运算符组合实现，减少重复代码
    friend bool operator!=(const Cents &c1, const Cents &c2) { return !(operator==(c1, c2)); } // != 是 == 的取反
    friend bool operator>(const Cents &c1, const Cents &c2) { return operator<(c2, c1); }      // > 交换 < 的操作数
    friend bool operator<=(const Cents &c1, const Cents &c2) { return !(operator>(c1, c2)); }  // <= 是 > 的取反
    friend bool operator>=(const Cents &c1, const Cents &c2) { return !(operator<(c1, c2)); }  // >= 是 < 的取反
};

int main()
{
    Cents dime{10};  // 10 美分
    Cents nickel{5}; // 5 美分

    // 测试所有重载的比较运算符
    if (nickel > dime)
        std::cout << "a nickel is greater than a dime.\n";
    if (nickel >= dime)
        std::cout << "a nickel is greater than or equal to a dime.\n";
    if (nickel < dime)
        std::cout << "a dime is greater than a nickel.\n";
    if (nickel <= dime)
        std::cout << "a dime is greater than or equal to a nickel.\n";
    if (nickel == dime)
        std::cout << "a dime is equal to a nickel.\n";
    if (nickel != dime)
        std::cout << "a dime is not equal to a nickel.\n";

    return 0;
}