#include <iostream>

struct Date
{
    int year{};
    int month{};
    int day{};

    // void print() // non-const
    // {
    //     std::cout << year << '/' << month << '/' << day;
    // }
    void print() const // const
    {
        std::cout << year << '/' << month << '/' << day;
    }
};
/*
答案在于，在 doSomething() 函数内部， date 被视为常量对象（因为它是通过常量引用传递的）。对于这个常量 date ，我们调用了非常量成员函数 print() 。由于不能在常量对象上调用非常量成员函数，这将导致编译错误。
*/
void doSomething(const Date &date)
{
    date.print();
}

int main()
{
    Date today{2020, 10, 14}; // non-const
    today.print();
    // const成员函数可以被常量对象调用， 也可以被非常量对象调用， 但是const对象只能调用const成员函数，
    // 常量对象上调用非常量成员函数，这将导致编译错误
    doSomething(today);

    return 0;
}