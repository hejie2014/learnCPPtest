#include <initializer_list> // for std::initializer_list
#include <iostream>

class Foo
{
public:
    Foo(int, int)
    {
        std::cout << "Foo(int, int)" << '\n';
    }
};

int main()
{
    Foo f1{1, 2}; // calls Foo(int, int)

    return 0;
}
/*
Foo(int, int)
*/

#include <initializer_list> // for std::initializer_list
#include <iostream>

class Foo
{
public:
    Foo(int, int)
    {
        std::cout << "Foo(int, int)" << '\n';
    }

    // We've added a list constructor
    Foo(std::initializer_list<int>)
    {
        std::cout << "Foo(std::initializer_list<int>)" << '\n';
    }
};

int main()
{
    // note that the following statement has not changed
    Foo f1{1, 2}; // now calls Foo(std::initializer_list<int>)

    return 0;
}
/*
尽管我们未对程序做其他修改，但该程序现在输出：

Foo(std::initializer_list<int>)
Warning  警告

Adding a list constructor to an existing class that did not have one may break existing programs.
为没有列表构造函数的现有类添加列表构造函数可能会破坏现有程序。
*/