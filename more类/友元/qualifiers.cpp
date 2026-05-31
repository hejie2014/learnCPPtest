#include <iostream>
#include <string>
#include <string_view>

class Employee
{
private:
    std::string m_name{};

public:
    Employee(std::string_view name) : m_name{name} {}
    /*
    为了解决这类问题，C++11 引入了一个鲜为人知的特性——引用限定符（ref-qualifier），它允许我们根据成员函数是在左值隐式对象上调用还是在右值隐式对象上调用，来重载该成员函数。利用这一特性，我们可以为 getName() 创建两个版本——一个用于隐式对象为左值的情况，另一个用于隐式对象为右值的情况。

    为了给这个函数添加引用限定符，我们在仅匹配左值隐式对象的重载版本上添加 ` & ` 限定符，在仅匹配右值隐式对象的重载版本上添加 ` && ` 限定符：

    我们的左值限定重载版本返回常量引用，而右值限定重载版本则按值返回。
    这使我们能够在隐式对象为左值时执行高效操作，而在隐式对象为右值时执行安全操作。
    std::string getName() && { return std::move(m_name); }
    */
    const std::string &getName() const & { return m_name; } //  & qualifier overloads function to match only lvalue implicit objects
    std::string getName() const && { return m_name; }       // && qualifier overloads function to match only rvalue implicit objects
};

// createEmployee() returns an Employee by value (which means the returned value is an rvalue)
Employee createEmployee(std::string_view name)
{
    Employee e{name};
    return e;
}

int main()
{
    Employee joe{"Joe"};
    std::cout << joe.getName() << '\n'; // Joe is an lvalue, so this calls std::string& getName() & (returns a reference)

    std::cout << createEmployee("Frank").getName() << '\n'; // Frank is an rvalue, so this calls std::string getName() && (makes a copy)

    return 0;
}