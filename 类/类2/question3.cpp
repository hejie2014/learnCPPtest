#include <iostream>

struct Fraction
{
    int numerator{0};
    int denominator{1};
};
// 获取值
Fraction getFraction()
{
    Fraction temp{};
    std::cout << "Enter a value for numerator: ";
    std::cin >> temp.numerator;
    std::cout << "Enter a value for denominator: ";
    std::cin >> temp.denominator;
    std::cout << '\n';

    return temp;
}
// 返回一个Fraction对象；注意这个对象是临时的；按值返回是右值
Fraction multiply(const Fraction &f1, const Fraction &f2)
{
    return {f1.numerator * f2.numerator, f1.denominator * f2.denominator};
}

void printFraction(const Fraction &f)
{
    std::cout << f.numerator << '/' << f.denominator << '\n';
}

int main()
{ // 获取用户输入；根据getFraction()返回的临时对象初始化f1
    Fraction f1{getFraction()};
    Fraction f2{getFraction()};

    std::cout << "Your fractions multiplied together: ";
    // multiply()返回一个临时对象；按值返回是右值；将这个临时对象传递给printFraction()；printFraction()接受一个const Fraction&参数；因此，临时对象被绑定到printFraction()的参数f上
    printFraction(multiply(f1, f2));

    return 0;
}