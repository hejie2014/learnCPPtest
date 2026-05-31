#include <iostream>

/**
 * @brief Auto_ptr2 类实现了一个简单的智能指针，具有移动语义
 * @tparam T 指针指向的数据类型
 */
template <typename T>
class Auto_ptr2
{
private:
    T *m_ptr{}; // 指向类型T的原始指针，默认初始化为nullptr
public:
    // Auto_ptr2 类的构造函数实现
    // 使用模板定义，可以接受任意类型的指针
    Auto_ptr2(T *ptr = nullptr) // 构造函数，参数为指向类型T的指针，默认值为nullptr
        : m_ptr(ptr)            // 初始化列表，将传入的指针ptr赋值给成员变量m_ptr
    {
        // 函数体为空，因为初始化列表已经完成了所有必要的初始化工作
    }

    ~Auto_ptr2()
    {
        delete m_ptr;
    }

    // A copy constructor that implements move semantics
    // 拷贝构造函数，实现移动语义
    Auto_ptr2(Auto_ptr2 &a) // note: not const
    {
        // We don't need to delete m_ptr here.  This constructor is only called when we're creating a new object, and m_ptr can't be set prior to this.
        // 将所有权从源对象转移到目标对象
        m_ptr = a.m_ptr;   // transfer our dumb pointer from the source to our local object
                           // 将源对象的指针设置为nullptr，以避免重复释放内存
        a.m_ptr = nullptr; // make sure the source no longer owns the pointer
    }

    // An assignment operator that implements move semantics
    // 赋值运算符，实现移动语义
    Auto_ptr2 &operator=(Auto_ptr2 &a) // note: not const
    {
        // 检查是否是自赋值，如果是，则直接返回当前对象
        if (&a == this)
            return *this;
        // 释放当前对象持有的内存
        delete m_ptr;      // make sure we deallocate any pointer the destination is already holding first
                           // 将源对象的指针转移到当前对象
        m_ptr = a.m_ptr;   // then transfer our dumb pointer from the source to the local object
                           // 将源对象的指针设置为nullptr，以避免重复释放内存
        a.m_ptr = nullptr; // make sure the source no longer owns the pointer
                           // 返回当前对象
        return *this;
    }

    T &operator*() const { return *m_ptr; }
    T *operator->() const { return m_ptr; }
    bool isNull() const { return m_ptr == nullptr; }
};

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    Auto_ptr2<Resource> res1(new Resource());
    // 只是创建了一个新的Auto_ptr2指针；并没有动态分配新的资源
    Auto_ptr2<Resource> res2; // Start as nullptr

    std::cout << "res1 is " << (res1.isNull() ? "null\n" : "not null\n");
    std::cout << "res2 is " << (res2.isNull() ? "null\n" : "not null\n");

    res2 = res1; // res2 assumes ownership, res1 is set to null

    std::cout << "Ownership transferred\n";

    std::cout << "res1 is " << (res1.isNull() ? "null\n" : "not null\n");
    std::cout << "res2 is " << (res2.isNull() ? "null\n" : "not null\n");

    return 0;
}