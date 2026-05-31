#include <iostream>

struct Employee
{
    int id{};
    int age{};
    double wage{};
};
// 重载输出运算符；以便打印结构体对象
std::ostream &operator<<(std::ostream &out, const Employee &e)
{
    out << e.id << ' ' << e.age << ' ' << e.wage;
    return out;
}

int main()
{
    Employee joe{2, 28}; // joe.wage will be value-initialized to 0.0
    std::cout << joe << '\n';

    return 0;
}
#include <iostream>

struct Employee
{
    int id{};
    int age{};
    double wage{};
};

std::ostream &operator<<(std::ostream &out, const Employee &e)
{
    out << "id: " << e.id << " age: " << e.age << " wage: " << e.wage;
    return out;
}

int main()
{
    Employee joe{2, 28}; // joe.wage will be value-initialized to 0.0
    std::cout << joe << '\n';

    return 0;
}