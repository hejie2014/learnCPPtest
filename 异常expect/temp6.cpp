#include <iostream>
#include <string>
#include <string_view>

/**
 * @brief 自定义数组异常类
 *
 * 这个类用于处理与数组操作相关的异常情况，提供了一个错误信息的存储和获取机制。
 */
class ArrayException
{
private:
    std::string m_error; // 存储错误信息的字符串成员变量

public:
    /**
     * @brief 构造函数
     * @param error 错误信息的字符串视图，用于初始化异常对象
     */
    ArrayException(std::string_view error)
        : m_error{error} // 使用成员初始化列表初始化错误信息
    {
    }

    /**
     * @brief 获取错误信息的常量引用
     * @return 返回存储的错误信息的常量引用
     */
    const std::string &getError() const { return m_error; }
};

class IntArray
{
private:
    int m_data[3]{}; // 存储整数的数组，初始化为0

public:
    IntArray() {} // 默认构造函数

    int getLength() const { return 3; } // 获取数组长度

    int &operator[](const int index) // 重载下标运算符
    {
        if (index < 0 || index >= getLength())     // 检查下标是否越界
            throw ArrayException{"Invalid index"}; // 抛出异常

        return m_data[index];
    }
};

int main()
{
    IntArray array;

    try
    {
        int value{array[5]}; // out of range subscript
    }
    // 捕获ArrayException异常;使用类的引用；避免拷贝
    catch (const ArrayException &exception)
    {
        std::cerr << "An array exception occurred (" << exception.getError() << ")\n";
    }
}

/*
Using such a class, we can have the exception return a description of the problem that occurred, which provides context for what went wrong. And since ArrayException is its own unique type, we can specifically catch exceptions thrown by the array class and treat them differently from other exceptions if we wish.
使用这样的类，我们可以让异常返回所发生问题的描述，从而为错误提供上下文信息。而且由于 ArrayException 是独立的独特类型，我们可以专门捕获数组类抛出的异常，并在需要时将其与其他异常区别处理。

Note that exception handlers should catch class exception objects by reference instead of by value. This prevents the compiler from making a copy of the exception at the point where it is caught, which can be expensive when the exception is a class object, and prevents object slicing when dealing with derived exception classes (which we’ll talk about in a moment). Catching exceptions by pointer should generally be avoided unless you have a specific reason to do so.
请注意，异常处理器应通过引用而非值来捕获类异常对象。这可以防止编译器在捕获异常时创建副本——当异常是类对象时，复制操作可能代价高昂；同时也能避免处理派生异常类（稍后我们将讨论）时出现对象切片问题。除非有特定理由，通常应避免通过指针捕获异常。
*/