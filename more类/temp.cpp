#include <iostream>
#include <string>
#include <string_view>

class Employee
{
public:
    using IDType = int;

    class Printer
    {
    public:
        void print(const Employee &e) const
        {
            // Printer can't access Employee's `this` pointer
            // so we can't print m_name and m_id directly
            // Instead, we have to pass in an Employee object to use
            // Because Printer is a member of Employee,
            // we can access private members e.m_name and e.m_id directly
            std::cout << e.m_name << " has id: " << e.m_id << '\n';
        }
    };

private:
    std::string m_name{};
    IDType m_id{};
    double m_wage{};

public:
    Employee(std::string_view name, IDType id, double wage)
        : m_name{name}, m_id{id}, m_wage{wage}
    {
    }

    // removed the access functions in this example (since they aren't used)
};

int main()
{
    const Employee john{"John", 1, 45000};
    const Employee::Printer p{}; // instantiate an object of the inner class
    // 实例化内部类的对象
    /*
 有一种情况下嵌套类更为常用。在标准库中，大多数迭代器类都被实现为它们所设计要遍历的容器的嵌套类。例如， std::string::iterator 被实现为 std::string 的嵌套类。我们将在后续章节中介绍迭代器。
    */
    p.print(john);

    return 0;
}