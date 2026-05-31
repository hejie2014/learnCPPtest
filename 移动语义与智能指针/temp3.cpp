/*
虽然仅删除移动构造函数和移动赋值运算符看似是创建可拷贝但不可移动对象的良策，但这会带来一个不良后果：在强制拷贝省略不适用的情况下，该类将无法按值返回。这是因为被删除的移动构造函数仍是已声明的函数，因此有资格参与重载决议。而按值返回时，编译器会优先选择被删除的移动构造函数而非未删除的拷贝构造函数。以下程序可说明这一点：
*/

#include <iostream>
#include <string>
#include <string_view>

class Name
{
private:
    std::string m_name{};

public:
    Name(std::string_view name) : m_name{name}
    {
    }

    Name(const Name &name) = default;
    Name &operator=(const Name &name) = default;

    Name(Name &&name) = delete;
    Name &operator=(Name &&name) = delete;

    const std::string &get() const { return m_name; }
};

Name getJoe()
{
    Name joe{"Joe"};
    return joe; // error: Move constructor was deleted
}

int main()
{
    Name n{getJoe()};

    std::cout << n.get() << '\n';

    return 0;
}
/*
temp3.cpp: In function 'Name getJoe()':
temp3.cpp:31:12: error: use of deleted function 'Name::Name(Name&&)'
   31 |     return joe; // error: Move constructor was deleted
      |            ^~~
temp3.cpp:22:5: note: declared here
   22 |     Name(Name &&name) = delete;
      |     ^~~~
temp3.cpp:31:12: note: use '-fdiagnostics-all-candidates' to display considered candidates
   31 |     return joe; // error: Move constructor was deleted
*/
