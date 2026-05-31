#include <iostream>

struct Employee
{
    int id{};
    int age{};
    double wage{};
};
// 关于临时对象还有几点补充：它们在定义时被创建并初始化，在创建它们的完整表达式结束时被销毁。临时对象的求值属于右值表达式，只能用于接受右值的位置。当临时对象作为函数参数使用时，它只会绑定到接受右值的参数上。这包括按值传递和按常量引用传递，但不包括按非常量引用传递和按地址传递。

void printEmployee(const Employee &employee) // note pass by reference here
{
    std::cout << "ID:   " << employee.id << '\n';
    std::cout << "Age:  " << employee.age << '\n';
    std::cout << "Wage: " << employee.wage << '\n';
}

int main()
{
    // Print Joe's information
    // 我们可以通过两种方式创建临时 Employee 。在第一个调用中，我们使用 Employee { 14, 32, 24.15 } 语法。这告诉编译器创建一个 Employee 对象，并用提供的初始化器对其进行初始化。这是首选的语法，因为它清楚地表明我们正在创建哪种临时对象，并且编译器不会误解我们的意图。
    printEmployee(Employee{14, 32, 24.15}); // construct a temporary Employee to pass to function (type explicitly specified) (preferred)

    std::cout << '\n';

    // Print Frank's information
    // 在第二次调用中，我们使用了 { 15, 28, 18.27 } 语法。编译器足够智能，能够理解所提供的参数必须转换为 Employee 才能使函数调用成功。请注意，这种形式被视为隐式转换，因此在仅接受显式转换的情况下将无法生效。
    printEmployee({15, 28, 18.27}); // construct a temporary Employee to pass to function (type deduced from parameter)

    return 0;
}