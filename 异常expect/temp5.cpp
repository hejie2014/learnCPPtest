#include <iostream>

class Member
{
public:
    Member()
    {
        std::cerr << "Member allocated some resources\n";
    }

    ~Member()
    {
        std::cerr << "Member cleaned up\n";
    }
};

class A
{
private:
    int m_x{};
    Member m_member;

public:
    A(int x) : m_x{x}
    {
        if (x <= 0)
            throw 1;
    }

    ~A()
    {
        std::cerr << "~A\n"; // should not be called
    }
};

int main()
{
    try
    {
        A a{0};
    }
    catch (int)
    {
        std::cerr << "Oops\n";
    }

    return 0;
}

/*
Member allocated some resources
Member cleaned up
Oops

In the above program, when class A throws an exception, all of the members of A are destructed. m_member’s destructor is called, providing an opportunity to clean up any resources that it allocated.
在上述程序中，当类 A 抛出异常时，A 的所有成员都会被销毁。m_member 的析构函数被调用，这为清理其分配的任何资源提供了机会。

This is part of the reason that RAII (covered in lesson 19.3 -- Destructors) is advocated so highly -- even in exceptional circumstances, classes that implement RAII are able to clean up after themselves.
这也是 RAII（在 19.3 课——析构函数中介绍）被如此推崇的部分原因——即使在异常情况下，实现 RAII 的类也能够自行清理。

However, creating a custom class like Member to manage a resource allocation isn’t efficient. Fortunately, the C++ standard library comes with RAII-compliant classes to manage common resource types, such as files (std::fstream, covered in lesson 28.6 -- Basic file I/O) and dynamic memory (std::unique_ptr and the other smart pointers, covered in 22.1 -- Introduction to smart pointers and move semantics).
然而，创建一个像 Member 这样的自定义类来管理资源分配并不高效。幸运的是，C++ 标准库提供了符合 RAII 规范的类来管理常见资源类型，例如文件（std::fstream，在第 28.6 课——基本文件 I/O 中介绍）和动态内存（std::unique_ptr 及其他智能指针，在第 22.1 课——智能指针和移动语义简介中介绍）
*/
