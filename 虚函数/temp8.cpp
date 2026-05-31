#include <iostream>
#include <string> // Employee 中使用了 std::string，需要包含此头文件

// ========== 基类 Base ==========
class Base
{
public:
    /*
     * 重载 operator<< 为友元函数
     * 注意：运算符重载不能是虚函数，因为它不是成员函数
     * 解决方法是：在运算符重载中调用一个虚成员函数 print()，
     * 从而通过多态实现正确的输出行为
     */
    friend std::ostream &operator<<(std::ostream &out, const Base &b)
    {
        // 将打印的实际工作委托给虚成员函数 print()
        // 这样当 b 实际指向派生类对象时，会调用派生类的 print() 版本
        return b.print(out);
    }

    /*
     * 虚成员函数 print()
     * 负责将对象的信息输出到 ostream
     * 由于是虚函数，派生类可以重写（override）它来实现多态输出
     */
    virtual std::ostream &print(std::ostream &out) const
    {
        out << "Base";
        return out;
    }

    // 虚析构函数（虽然此处未显式声明，但基类通常需要虚析构函数以保证正确析构）
    // 本示例为简单起见省略，但实际代码中建议添加：virtual ~Base() = default;
};

// ========== 辅助结构体 Employee ==========
struct Employee
{
    std::string name{}; // 员工姓名
    int id{};           // 员工ID

    /*
     * 为 Employee 重载 operator<<
     * 也是一个友元函数，用于将 Employee 的信息输出到流
     * 注意：这不是虚函数，仅用于 Employee 自身的输出
     */
    friend std::ostream &operator<<(std::ostream &out, const Employee &e)
    {
        out << "Employee(" << e.name << ", " << e.id << ")";
        return out;
    }
};

// ========== 派生类 Derived ==========
class Derived : public Base
{
private:
    Employee m_e{}; // Derived 类包含一个 Employee 类型的成员变量

public:
    // 构造函数，接受一个 Employee 对象并用它初始化 m_e
    Derived(const Employee &e)
        : m_e{e}
    {
    }

    /*
     * 重写（override）基类的虚函数 print()
     * 这样当我们通过基类引用或指针调用 print() 时，
     * 如果实际对象是 Derived，则会调用这个版本
     */
    std::ostream &print(std::ostream &out) const override
    {
        out << "Derived: ";

        // 输出内部的 Employee 成员
        // 这里会自动调用 Employee 的 operator<<
        out << m_e;

        return out;
    }
};

// ========== 主函数，演示多态输出 ==========
int main()
{
    // 创建一个基类对象并输出
    Base b{};
    std::cout << b << '\n'; // 输出 "Base"，调用 Base::print()

    // 创建一个派生类对象，其中包含一个 Employee 成员
    Derived d{Employee{"Jim", 4}};
    std::cout << d << '\n'; // 输出 "Derived: Employee(Jim, 4)"
                            // 虽然 operator<< 只定义为接受 Base 的引用，
                            // 但派生类对象可以隐式转换为基类引用，因此这里可以工作

    // 基类引用绑定到派生类对象
    Base &bref{d};
    std::cout << bref << '\n'; // 输出 "Derived: Employee(Jim, 4)"
                               // 由于 print() 是虚函数，这里发生多态调用，
                               // 实际执行的是 Derived::print()

    return 0;
}

/*
Base
Derived: Employee(Jim, 4)
Derived: Employee(Jim, 4)


在这个版本中， Base::operator<< 本身不执行任何打印操作，而是调用虚成员函数 print() 并将流对象传递给它。 print() 函数随后使用该流对象完成自身的打印工作。 Base::print() 利用流对象打印"Base"。更有趣的是， Derived::print() 使用流对象同时打印"Derived: "并调用 Employee::operator<< 来打印成员 m_e 的值。后者若放在之前的示例中实现起来会更具挑战性！
*/