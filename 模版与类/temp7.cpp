#include <iostream>
#include <type_traits> // for std::is_pointer_v and std::is_null_pointer_v

template <typename T>
class Storage
{
    // Make sure T isn't a pointer or a std::nullptr_t
    static_assert(!std::is_pointer_v<T> && !std::is_null_pointer_v<T>, "Storage<T*> and Storage<nullptr> disallowed");

private:
    T m_value{};

public:
    Storage(T value)
        : m_value{value}
    {
    }

    void print()
    {
        std::cout << m_value << '\n';
    }
};

int main()
{
    double d{1.2};

    Storage s1{d}; // ok
    s1.print();

    Storage s2{&d}; // static_assert because T is a pointer
    s2.print();

    Storage s3{nullptr}; // static_assert because T is a nullptr
    s3.print();

    return 0;
}
/*
Have Storage<T*> make a copy of the object on the heap. If you do all the heap memory management yourself, this requires overloading the constructor, copy constructor, copy assignment, and destructor. An easier alternative is to just use std::unique_ptr (which we cover in lesson 22.5 -- std::unique_ptr):
让 Storage<T*> 在堆上创建对象的副本。如果你自行管理所有堆内存，则需要重载构造函数、拷贝构造函数、拷贝赋值运算符和析构函数。更简单的替代方案是直接使用 std::unique_ptr （我们在第 22.5 课——std::unique_ptr 中介绍过）。
*/

#include <iostream>
#include <type_traits> // for std::is_pointer_v and std::is_null_pointer_v
#include <memory>

template <typename T>
class Storage
{
    // Make sure T isn't a pointer or a std::nullptr_t
    static_assert(!std::is_pointer_v<T> && !std::is_null_pointer_v<T>, "Storage<T*> and Storage<nullptr> disallowed");

private:
    T m_value{};

public:
    Storage(T value)
        : m_value{value}
    {
    }

    void print()
    {
        std::cout << m_value << '\n';
    }
};

template <typename T>
class Storage<T *>
{
private:
    std::unique_ptr<T> m_value{}; // use std::unique_ptr to automatically deallocate when Storage is destroyed

public:
    Storage(T *value)
        : m_value{std::make_unique<T>(value ? *value : 0)} // or throw exception when !value
    {
    }

    void print()
    {
        if (m_value)
            std::cout << *m_value << '\n';
    }
};

int main()
{
    double d{1.2};

    Storage s1{d}; // ok
    s1.print();

    Storage s2{&d}; // ok, copies d on heap
    s2.print();

    return 0;
}

/*
Using partial template class specialization to create separate pointer and non-pointer implementations of a class is extremely useful when you want a class to handle both differently, but in a way that’s completely transparent to the end-user.
使用部分模板类特化来创建类的指针和非指针独立实现，在希望类以完全对最终用户透明的方式分别处理这两种情况时极为有用。
*/