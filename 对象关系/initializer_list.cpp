/*
你也可以通过重载赋值运算符，使其接受一个 `std::initializer_list` 参数，从而使用 `std::initializer_list` 为类赋予新值。其工作原理与上述类似。我们将在下面的小测验解答中展示一个如何实现这一点的示例。

Note that if you implement a constructor that takes a std::initializer_list, you should ensure you do at least one of the following:
请注意，如果你实现了一个接受 `std::initializer_list` 的构造函数，应确保至少执行以下操作之一：

Provide an overloaded list assignment operator
提供重载的列表赋值运算符
Provide a proper deep-copying copy assignment operator
提供一个合适的深拷贝复制赋值运算符
Delete the copy assignment operator
删除复制赋值运算符
Here’s why: consider the following class (which doesn’t have any of these things), along with a list assignment statement:
原因如下：考虑以下类（它没有上述任何内容），以及一个列表赋值语句：
*/

#include <algorithm>        // for std::copy()
#include <cassert>          // for assert()
#include <initializer_list> // for std::initializer_list
#include <iostream>

class IntArray
{
private:
    int m_length{};
    int *m_data{};

public:
    IntArray() = default;

    IntArray(int length)
        : m_length{length}, m_data{new int[static_cast<std::size_t>(length)]{}}
    {
    }

    IntArray(std::initializer_list<int> list)     // allow IntArray to be initialized via list initialization
        : IntArray(static_cast<int>(list.size())) // use delegating constructor to set up initial array
    {
        // Now initialize our array from the list
        std::copy(list.begin(), list.end(), m_data);
    }

    ~IntArray()
    {
        delete[] m_data;
    }

    //	IntArray(const IntArray&) = delete; // to avoid shallow copies
    //	IntArray& operator=(const IntArray& list) = delete; // to avoid shallow copies

    int &operator[](int index)
    {
        assert(index >= 0 && index < m_length);
        return m_data[index];
    }

    int getLength() const { return m_length; }
};

int main()
{
    IntArray array{};
    array = {1, 3, 5, 7, 9, 11}; // Here's our list assignment statement

    for (int count{0}; count < array.getLength(); ++count)
        std::cout << array[count] << ' '; // undefined behavior

    return 0;
}
/*
First, the compiler will note that an assignment function taking a std::initializer_list doesn’t exist. Next it will look for other assignment functions it could use, and discover the implicitly provided copy assignment operator. However, this function can only be used if it can convert the initializer list into an IntArray. Because { 1, 3, 5, 7, 9, 11 } is a std::initializer_list, the compiler will use the list constructor to convert the initializer list into a temporary IntArray. Then it will call the implicit assignment operator, which will shallow copy the temporary IntArray into our array object.
首先，编译器会注意到不存在接受 std::initializer_list 的赋值函数。接着它会寻找其他可用的赋值函数，并发现隐式提供的拷贝赋值运算符。然而，只有当该函数能将初始化列表转换为 IntArray 时才能使用。由于{ 1, 3, 5, 7, 9, 11 }是 std::initializer_list 类型，编译器会使用列表构造函数将初始化列表转换为临时 IntArray 对象。随后调用隐式赋值运算符，将临时 IntArray 浅拷贝到我们的数组对象中。

At this point, both the temporary IntArray’s m_data and array->m_data point to the same address (due to the shallow copy). You can already see where this is going.
此时，临时 IntArray 对象的 m_data 和 array->m_data 指向了同一地址（由于浅拷贝）。后续发展已不言而喻。

At the end of the assignment statement, the temporary IntArray is destroyed. That calls the destructor, which deletes the temporary IntArray’s m_data. This leaves array->m_data as a dangling pointer. When you try to use array->m_data for any purpose (including when array goes out of scope and the destructor goes to delete m_data), you’ll get undefined behavior.
在赋值语句结束时，临时 IntArray 对象被销毁。这会调用析构函数，删除临时 IntArray 的 m_data。这使得 array->m_data 成为悬空指针。当你尝试以任何方式使用 array->m_data 时（包括当 array 离开作用域、析构函数准备删除 m_data 时），都会导致未定义行为。

Best practice  最佳实践

If you provide list construction, it’s a good idea to provide list assignment as well.
如果你提供了列表构造，最好也提供列表赋值。
*/