#include <iostream>

class Accumulator
{
private:
    int m_value{0};

public:
    void add(int value) { m_value += value; }

    // Here is the friend declaration that makes non-member function void print(const Accumulator& accumulator) a friend of Accumulator
    // 声明一个友元函数
    friend void print(const Accumulator &accumulator);
};
// 我们声明了一个名为 print() 的非成员函数，它接受一个 Accumulator 类的对象。由于 print() 不是 Accumulator 类的成员，它通常无法访问私有成员 m_value 。但是，Accumulator 类通过友元声明将 print(const Accumulator& accumulator) 设为友元，因此现在允许访问。
// 由于 print() 是一个非成员函数（因此没有隐式对象;this），我们必须显式地向 print() 传递一个 Accumulator 对象才能进行操作。
void print(const Accumulator &accumulator)
{
    // Because print() is a friend of Accumulator
    // it can access the private members of Accumulator
    std::cout << accumulator.m_value;
}

int main()
{
    Accumulator acc{};
    acc.add(5); // add 5 to the accumulator

    print(acc); // call the print() non-member function

    return 0;
}