#include <iostream>

template <typename T>
class Storage
{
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

template <>
void Storage<double>::print() // fully specialized for type double
{
    std::cout << std::scientific << m_value << '\n';
}

int main()
{
    // Define some storage units
    Storage i{5};
    Storage d{6.7}; // will cause Storage<double> to be implicitly instantiated

    // Print out some values
    i.print(); // calls Storage<int>::print (instantiated from Storage<T>)
    d.print(); // calls Storage<double>::print (called from explicit specialization of Storage<double>::print())
}
int main()
{
    double d{1.2};
    double *ptr{&d};

    Storage s{ptr};
    s.print();

    return 0;
}
/*
On the authors machine, this produced the result:
在作者机器上，这产生了以下结果：

0x7ffe164e0f50
What happened? Because ptr is a double*, s has type Storage<double*>, which means m_value has type double*. When the constructor is invoked, m_value receives a copy of the address that ptr is holding, and it is this address that is printed when the print() member function is called.
发生了什么？因为 ptr 是一个 double* ， s 的类型是 Storage<double*> ，这意味着 m_value 的类型是 double* 。当构造函数被调用时， m_value 接收了 ptr 所持有的地址副本，而正是这个地址在调用 print() 成员函数时被打印出来。

So how do we fix this?
那么如何解决这个问题呢？

One option would be to add a full specialization for type double*:
一种方法是为 double* 类型添加一个完全特化：
*/

#include <iostream>

template <typename T>
class Storage
{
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

template <>
void Storage<double *>::print() // fully specialized for type double*
{
    if (m_value)
        std::cout << std::scientific << *m_value << '\n';
}

template <>
void Storage<double>::print() // fully specialized for type double (for comparison, not used)
{
    std::cout << std::scientific << m_value << '\n';
}

int main()
{
    double d{1.2};
    double *ptr{&d};

    Storage s{ptr};
    s.print(); // calls Storage<double*>::print()

    return 0;
}

/*
This now prints the correct result:
现在它打印出了正确的结果：

1.200000e+00
But this only solves the problem when T is of type double*. What about when T is int*, or char*, or any other pointer type?
但这仅解决了当 T 为 double* 类型时的问题。当 T 是 int* 、 char* 或任何其他指针类型时又该如何处理？

We really don’t want to have to create a full specialization for every pointer type. And in fact, it’s not even possible, because the user can always pass in a pointer to a program-defined type.
我们真的不想为每一种指针类型都创建一个完全特化。而且实际上这也不可能做到，因为用户总是可以传入指向程序定义类型的指针。
*/

#include <iostream>

template <typename T>
class Storage // This is our primary template class (same as previous)
{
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

template <typename T> // we still have a type template parameter
class Storage<T *>    // This is partially specialized for T*
{
private:
    T *m_value{};

public:
    Storage(T *value)
        : m_value{value}
    {
    }

    void print();
};

template <typename T>
void Storage<T *>::print() // This is a non-specialized function of partially specialized class Storage<T*>
{
    if (m_value)
        std::cout << std::scientific << *m_value << '\n';
}

int main()
{
    double d{1.2};
    double *ptr{&d};

    Storage s{ptr}; // instantiates Storage<double*> from partially specialized class
    s.print();      // calls Storage<double*>::print()

    return 0;
}

/*
We’ve defined Storage<T*>::print() outside the class just to show how it’s done, and to show that the definition is identical to the partially specialized function Storage<T*>::print() that did not work above. However, now that Storage<T*> is a partially specialized class, Storage<T*>::print() is no longer partially specialized -- it is a non-specialized function, which is why it is allowed.
我们在类外部定义了 Storage<T*>::print() ，仅用于演示其实现方式，并说明该定义与上述无法正常工作的部分特化函数 Storage<T*>::print() 完全相同。然而，由于 Storage<T*> 现在是部分特化的类， Storage<T*>::print() 不再属于部分特化——它已成为非特化函数，因此允许这样定义。

It’s worth noting that our type template parameter is defined as T, not T*. This means that T will be deduced as the non-pointer type, so we have to use T* anywhere we want a pointer to T. It’s also worth a reminder that the partial specialization Storage<T*> needs to be defined after the primary template class Storage<T>.
值得注意的是，我们的类型模板参数被定义为 T ，而非 T* 。这意味着 T 将被推导为非指针类型，因此凡需指向 T 的指针处都必须使用 T* 。同样需要提醒的是，偏特化版本 Storage<T*> 必须在主模板类 Storage<T> 之后定义。
*/