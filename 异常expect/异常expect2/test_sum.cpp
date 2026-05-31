/*
Write a Fraction class that has a constructor that takes a numerator and a denominator. If the user passes in a denominator of 0, throw an exception of type std::runtime_error (included in the stdexcept header). In your main program, ask the user to enter two integers. If the Fraction is valid, print the fraction. If the Fraction is invalid, catch a std::exception, and tell the user that they entered an invalid fraction.
编写一个 Fraction 类，其构造函数接受分子和分母参数。如果用户传入的分母为 0，则抛出 std::runtime_error 类型的异常（该异常包含在 stdexcept 头文件中）。在主程序中，要求用户输入两个整数。如果分数有效，则打印该分数；如果分数无效，则捕获 std::exception，并告知用户输入了无效分数。
Here’s what one run of the program should output:
以下是程序一次运行应输出的内容：

Enter the numerator: 5
Enter the denominator: 0
Invalid denominator
*/
#include <iostream>
#include <stdexcept> // for std::runtime_error
#include <exception> // for std::exception

/**
 * @brief 分数类，用于表示和处理分数
 */
class Fraction
{
private:
    int m_numerator = 0;   // 分子，默认值为0
    int m_denominator = 1; // 分母，默认值为1

public:
    Fraction(int numerator = 0, int denominator = 1)
        : m_numerator{numerator}, m_denominator{denominator}
    {
        // 检查分母是否为0
        if (m_denominator == 0)
            // 抛出异常
            throw std::runtime_error("Invalid denominator");
    }

    friend std::ostream &operator<<(std::ostream &out, const Fraction &f1);
};

// 重载输出运算符
std::ostream &operator<<(std::ostream &out, const Fraction &f1)
{
    out << f1.m_numerator << '/' << f1.m_denominator;
    return out;
}

int main()
{
    std::cout << "Enter the numerator: ";
    int numerator{};
    std::cin >> numerator;

    std::cout << "Enter the denominator: ";
    int denominator{};
    std::cin >> denominator;

    // 使用try-catch块来处理可能出现的异常
    try
    {
        // 尝试创建一个Fraction对象，使用提供的分子和分母
        Fraction f{numerator, denominator};
        // 如果创建成功，输出分数对象
        std::cout << "Your fraction is: " << f << '\n';
    }
    // 捕获并处理标准异常
    catch (const std::exception &e)
    {
        // 输出异常信息到标准错误流
        std::cerr << e.what() << '\n';
    }

    return 0;
}