/*
在这种情况下，由大量重复语句引入的冗余问题更为突出，因此最好能有一个单一实现供两个重载版本共用。但具体该如何操作呢？通常我们会简单地让一个函数基于另一个函数实现（例如让一个函数调用另一个函数）。但在这个场景下操作起来有些棘手。const 版本的函数不能调用非 const 版本，因为这会要求丢弃 const 对象的常量性。而非 const 版本的函数虽然可以调用 const 版本，但 const 版本返回的是 const 引用，而我们需要的却是非 const 引用。幸运的是，有一种方法可以解决这个问题。

The preferred solution is as follows:
首选解决方案如下：

Implement the logic for the const version of the function.
实现 const 版本函数的逻辑。
Have the non-const function call the const function and use const_cast to remove the const.
让非 const 函数调用 const 函数，并使用 const_cast 移除 const 限定。
*/

#include <iostream>
#include <utility> // for std::as_const

class IntList
{
private:
    int m_list[10]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}; // give this class some initial state for this example

public:
    int &operator[](int index)
    {
        // use std::as_const to get a const version of `this` (as a reference)
        // so we can call the const version of operator[]
        // then const_cast to discard the const on the returned reference
        return const_cast<int &>(std::as_const(*this)[index]);
    }

    const int &operator[](int index) const
    {
        return m_list[index];
    }
};

int main()
{
    IntList list{};
    list[2] = 3; // okay: calls non-const version of operator[]
    std::cout << list[2] << '\n';

    const IntList clist{};
    // clist[2] = 3; // compile error: clist[2] returns const reference, which we can't assign to
    std::cout << clist[2] << '\n';

    return 0;
}
//
#include <cassert>  // for assert()
#include <iterator> // for std::size()

class IntList
{
private:
    int m_list[10]{};

public:
    int &operator[](int index)
    {
        assert(index >= 0 && static_cast<std::size_t>(index) < std::size(m_list));

        return m_list[index];
    }
};
// 如果你不想使用断言（在非调试构建中会被编译掉），可以改用 if 语句和你偏好的错误处理方法（例如抛出异常、调用 std::exit 等）：
#include <iterator> // for std::size()

class IntList
{
private:
    int m_list[10]{};

public:
    int &operator[](int index)
    {
        if (!(index >= 0 && static_cast<std::size_t>(index) < std::size(m_list)))
        {
            // handle invalid index here
        }

        return m_list[index];
    }
};

//
#include <iostream>
#include <string_view> // C++17

class Stupid
{
private:
public:
    void operator[](std::string_view index);
};

// It doesn't make sense to overload operator[] to print something
// but it is the easiest way to show that the function parameter can be a non-integer
void Stupid::operator[](std::string_view index)
{
    std::cout << index;
}
// 重载 operator[] 以接受 std::string 参数，在编写某些类型的类（例如使用单词作为索引的类）时会非常有用。
int main()
{
    Stupid stupid{};
    stupid["Hello, world!"];

    return 0;
}