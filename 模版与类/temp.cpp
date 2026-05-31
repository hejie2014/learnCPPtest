#ifndef ARRAY_H
#define ARRAY_H

#include <cassert>

template <typename T> // added
class Array
{
private:
    int m_length{};
    T *m_data{}; // changed type to T

public:
    Array(int length)
    {
        assert(length > 0);
        m_data = new T[length]{}; // allocated an array of objects of type T
        m_length = length;
    }

    Array(const Array &) = delete;
    Array &operator=(const Array &) = delete;

    ~Array()
    {
        delete[] m_data;
    }

    void erase()
    {
        delete[] m_data;
        // We need to make sure we set m_data to 0 here, otherwise it will
        // be left pointing at deallocated memory!
        m_data = nullptr;
        m_length = 0;
    }

    // templated operator[] function defined below
    T &operator[](int index); // now returns a T&

    int getLength() const { return m_length; }
};

// member functions defined outside the class need their own template declaration
template <typename T>
T &Array<T>::operator[](int index) // now returns a T&
{
    assert(index >= 0 && index < m_length);
    return m_data[index];
}

#endif

/*
As you can see, this version is almost identical to the IntArray version, except we’ve added the template declaration, and changed the contained data type from int to T.
如你所见，这个版本与 IntArray 版本几乎完全相同，只是我们添加了模板声明，并将包含的数据类型从 int 改为 T。

Note that we’ve also defined the operator[] function outside of the class declaration. This isn’t necessary, but new programmers typically stumble when trying to do this for the first time due to the syntax, so an example is instructive. Each templated member function defined outside the class declaration needs its own template declaration. Also, note that the name of the templated array class is Array<T>, not Array -- Array would refer to a non-templated version of a class named Array, unless Array is used inside of the class. For example, the copy constructor and copy-assignment operator used Array rather than Array<T>. When the class name is used without template arguments inside of the class, the arguments are the same as the ones of the current instantiation.
请注意，我们还在类声明外部定义了 operator[] 函数。这并非必要，但由于语法原因，新手程序员首次尝试这样做时通常会遇到困难，因此提供一个示例具有指导意义。每个在类声明外部定义的模板化成员函数都需要自己的模板声明。另外，请注意模板化数组类的名称是 Array，而不是 Array——除非在类内部使用，否则 Array 指的是名为 Array 的非模板化版本。例如，拷贝构造函数和拷贝赋值运算符使用的是 Array 而非 Array。当在类内部使用不带模板参数的类名时，这些参数与当前实例化的参数相同。
*/

#include <iostream>
#include "Array.h"

int main()
{
    const int length{12};
    Array<int> intArray{length};
    Array<double> doubleArray{length};

    for (int count{0}; count < length; ++count)
    {
        intArray[count] = count;
        doubleArray[count] = count + 0.5;
    }

    for (int count{length - 1}; count >= 0; --count)
        std::cout << intArray[count] << '\t' << doubleArray[count] << '\n';

    return 0;
}