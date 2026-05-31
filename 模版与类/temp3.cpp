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

// Explicit class template specialization for Storage<double>
// Note how redundant this is
template <>
class Storage<double>
{
private:
    double m_value{};

public:
    Storage(double value)
        : m_value{value}
    {
    }

    void print();
};

// We're going to define this outside the class for reasons that will become obvious shortly
// This is a normal (non-specialized) member function definition (for member function print of specialized class Storage<double>)
void Storage<double>::print()
{
    std::cout << std::scientific << m_value << '\n';
}

int main()
{
    // Define some storage units
    Storage i{5};
    Storage d{6.7}; // uses explicit specialization Storage<double>

    // Print out some values
    i.print(); // calls Storage<int>::print (instantiated from Storage<T>)
    d.print(); // calls Storage<double>::print (called from explicit specialization of Storage<double>)
}

/*
However, note how much redundancy there is here. We’ve duplicated an entire class definition just so that we can change one member function!
然而，请注意这里存在大量冗余。我们仅仅为了修改一个成员函数，就重复了整个类的定义！

Fortunately, we can do better. C++ does not require us to explicitly specialize Storage<double> to explicitly specialize Storage<double>::print(). Instead, we can let the compiler implicitly specialize Storage<double> from Storage<T>, and provide an explicit specialization of just Storage<double>::print()! Here’s what that looks like:
幸运的是，我们可以做得更好。C++并不要求我们显式特化 Storage<double> 来显式特化 Storage<double>::print() 。相反，我们可以让编译器从 Storage<T> 隐式特化出 Storage<double> ，然后仅对 Storage<double>::print() 提供显式特化！具体实现如下：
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

// This is a specialized member function definition
// Explicit function specializations are not implicitly inline, so make this inline if put in header file
template <>
void Storage<double>::print()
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