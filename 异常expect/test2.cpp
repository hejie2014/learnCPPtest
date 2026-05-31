#include <exception> // for std::exception
#include <iostream>
#include <string>
#include <string_view>

class ArrayException : public std::exception
{
private:
    std::string m_error{}; // handle our own string

public:
    ArrayException(std::string_view error)
        : m_error{error}
    {
    }

    // std::exception::what() returns a const char*, so we must as well
    const char *what() const noexcept override { return m_error.c_str(); }
};

class IntArray
{
private:
    int m_data[3]{}; // assume array is length 3 for simplicity

public:
    IntArray() {}

    int getLength() const { return 3; }

    int &operator[](const int index)
    {
        if (index < 0 || index >= getLength())
            throw ArrayException("Invalid index");

        return m_data[index];
    }
};

int main()
{
    IntArray array;

    try
    {
        int value{array[5]};
    }
    catch (const ArrayException &exception) // derived catch blocks go first
    {
        std::cerr << "An array exception occurred (" << exception.what() << ")\n";
    }
    catch (const std::exception &exception)
    {
        std::cerr << "Some other std::exception occurred (" << exception.what() << ")\n";
    }
}

/*
Note that virtual function what() has specifier noexcept (which means the function promises not to throw exceptions itself). Therefore, our override should also have specifier noexcept.
注意虚函数 what() 带有 noexcept 说明符（这意味着该函数承诺自身不会抛出异常）。因此，我们的重写函数也应带有 noexcept 说明符。

Because std::runtime_error already has string handling capabilities, it’s also a popular base class for derived exception classes. std::runtime_error can take a C-style string parameter, or a const std::string& parameter.
由于 std::runtime_error 已经具备字符串处理能力，它也是派生异常类的常用基类。std::runtime_error 可以接受 C 风格字符串参数或 const std::string& 参数。

Here’s the same example derived from std::runtime_error instead:
以下是从 std::runtime_error 派生的相同示例：
*/

#include <exception> // for std::exception
#include <iostream>
#include <stdexcept> // for std::runtime_error
#include <string>

class ArrayException : public std::runtime_error
{
public:
    // std::runtime_error takes either a null-terminated const char* or a const std::string&.
    // We will follow their lead and take a const std::string&
    ArrayException(const std::string &error)
        : std::runtime_error{error} // std::runtime_error will handle the string
    {
    }

    // no need to override what() since we can just use std::runtime_error::what()
};

class IntArray
{
private:
    int m_data[3]{}; // assume array is length 3 for simplicity

public:
    IntArray() {}

    int getLength() const { return 3; }

    int &operator[](const int index)
    {
        if (index < 0 || index >= getLength())
            throw ArrayException("Invalid index");

        return m_data[index];
    }
};

int main()
{
    IntArray array;

    try
    {
        int value{array[5]};
    }
    catch (const ArrayException &exception) // derived catch blocks go first
    {
        std::cerr << "An array exception occurred (" << exception.what() << ")\n";
    }
    catch (const std::exception &exception)
    {
        std::cerr << "Some other std::exception occurred (" << exception.what() << ")\n";
    }
}
/*
It’s up to you whether you want create your own standalone exception classes, use the standard exception classes, or derive your own exception classes from std::exception or std::runtime_error. All are valid approaches depending on your aims.
你可以根据自己的目标，选择创建独立的异常类、使用标准异常类，或从 std::exception 或 std::runtime_error 派生自己的异常类。这些方法都是有效的。
*/