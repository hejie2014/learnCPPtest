#include <cassert>
#include <iostream>

// 由于这些默认版本在拷贝此类时完全适用，因此在这种情况下我们确实没有必要自行编写这些函数的版本。
class Fraction
{
private:
    int m_numerator{0};
    int m_denominator{1};

public:
    // Default constructor
    Fraction(int numerator = 0, int denominator = 1)
        : m_numerator{numerator}, m_denominator{denominator}
    {
        assert(denominator != 0);
    }

    // Possible implementation of implicit copy constructor
    Fraction(const Fraction &f)
        : m_numerator{f.m_numerator}, m_denominator{f.m_denominator}
    {
    }

    // Possible implementation of implicit assignment operator
    Fraction &operator=(const Fraction &fraction)
    {
        // self-assignment guard
        if (this == &fraction)
            return *this;

        // do the copy
        m_numerator = fraction.m_numerator;
        m_denominator = fraction.m_denominator;

        // return the existing object so we can chain this operator
        return *this;
    }

    friend std::ostream &operator<<(std::ostream &out, const Fraction &f1)
    {
        out << f1.m_numerator << '/' << f1.m_denominator;
        return out;
    }
};

//

#include <cstring> // for strlen()
#include <cassert> // for assert()

class MyString
{
private:
    char *m_data{};
    int m_length{};

public:
    MyString(const char *source = "")
    {
        assert(source); // make sure source isn't a null string

        // Find the length of the string
        // Plus one character for a terminator
        m_length = std::strlen(source) + 1;

        // Allocate a buffer equal to this length
        m_data = new char[m_length];

        // Copy the parameter string into our internal buffer
        for (int i{0}; i < m_length; ++i)
            m_data[i] = source[i];
    }

    ~MyString() // destructor
    {
        // We need to deallocate our string
        delete[] m_data;
    }

    char *getString() { return m_data; }
    int getLength() { return m_length; }
};
MyString::MyString(const MyString &source)
    : m_length{source.m_length}, m_data{source.m_data}
{
}

#include <iostream>

int main()
{
    MyString hello{"Hello, world!"};
    // 注意这个是一个块作用域的变量，当它离开作用域时，它会被销毁，这会导致hello内部的指针指向一个无效的内存位置
    {
        MyString copy{hello}; // use default copy constructor
        // 调用默认的拷贝构造函数，它只是复制了指针，所以两者都指向同一个内存位置
    } // copy is a local variable, so it gets destroyed here.  The destructor deletes copy's string, which leaves hello with a dangling pointer
    // 当我们销毁copy时，调用析构函数，释放内存，它将删除其内部的字符串，这会导致hello内部的指针指向一个无效的内存位置
    // 在这里，hello内部的指针指向一个无效的内存位置，当我们尝试访问它时，将导致未定义行为
    std::cout << hello.getString() << '\n'; // this will have undefined behavior

    return 0;
}

/*
当 copy 离开作用域时，MyString 的析构函数会在 copy 上被调用。析构函数会释放 copy.m_data 和 hello.m_data 共同指向的那块动态分配的内存！因此，通过销毁 copy，我们（无意中）也影响了 hello。变量 copy 随后被销毁，但 hello.m_data 仍然指向已被释放的（无效的）内存！

现在你可以看到为什么这个程序存在未定义行为。我们删除了 hello 所指向的字符串，而现在正试图打印已不再分配的内存中的值。
这个问题的根源在于拷贝构造函数执行的浅拷贝——在拷贝构造函数或重载的赋值运算符中对指针值进行浅拷贝几乎总是会带来麻烦。
*/

//
// assumes m_data is initialized
void MyString::deepCopy(const MyString &source)
{
    // first we need to deallocate any value that this string is holding!
    delete[] m_data;

    // because m_length is not a pointer, we can shallow copy it
    m_length = source.m_length;

    // m_data is a pointer, so we need to deep copy it if it is non-null
    if (source.m_data)
    {
        // allocate memory for our copy
        m_data = new char[m_length];

        // do the copy
        for (int i{0}; i < m_length; ++i)
            m_data[i] = source.m_data[i];
    }
    else
        m_data = nullptr;
}

// Copy constructor
MyString::MyString(const MyString &source)
{
    deepCopy(source);
}
// 如你所见，这比简单的浅拷贝要复杂得多！首先，我们必须检查源对象是否确实包含字符串（第 11 行）。如果存在，则分配足够的内存来保存该字符串的副本（第 14 行）。最后，我们需要手动复制字符串（第 17 和 18 行）。

// Assignment operator
MyString &MyString::operator=(const MyString &source)
{
    // check for self-assignment
    // 检查自我赋值
    if (this != &source)
    {
        // now do the deep copy
        deepCopy(source);
    }

    return *this;
}

/*
Note that our assignment operator is very similar to our copy constructor, but there are three major differences:
注意，我们的赋值运算符与拷贝构造函数非常相似，但存在三个主要区别：

We added a self-assignment check.
我们添加了一个自我赋值检查。
We return *this so we can chain the assignment operator.
返回 *this 以便我们可以链式调用赋值运算符。
We need to explicitly deallocate any value that the string is already holding (so we don’t have a memory leak when m_data is reallocated later). This is handled inside deepCopy().
我们需要显式释放字符串已持有的任何值（这样当稍后重新分配 `m_data` 时就不会发生内存泄漏）。这一操作在 `deepCopy()` 内部处理。
*/