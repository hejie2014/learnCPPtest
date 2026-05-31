#include <iostream>

// Same as above
template <typename T>
class Auto_ptr1
{
    T *m_ptr{};

public:
    Auto_ptr1(T *ptr = nullptr)
        : m_ptr(ptr)
    {
    }

    ~Auto_ptr1()
    {
        delete m_ptr;
    }

    T &operator*() const { return *m_ptr; }
    T *operator->() const { return m_ptr; }
};

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    Auto_ptr1<Resource> res1(new Resource());
    // 同时指向同一个对象，res1和res2都指向同一个对象，当res1和res2都销毁时，会重复释放同一个对象，导致程序崩溃
    Auto_ptr1<Resource> res2(res1); // Alternatively, don't initialize res2 and then assign res2 = res1;

    return 0;
} // res1 and res2 go out of scope here
/*
Resource acquired
Resource destroyed
Resource destroyed
很可能（但不一定）此时你的程序会崩溃。现在发现问题了吗？由于我们没有提供拷贝构造函数或赋值运算符，C++会为我们提供默认版本。而它提供的这些函数执行的是浅拷贝。因此当我们用 res1 初始化 res2 时，两个 Auto_ptr1 变量都指向同一个 Resource。当 res2 离开作用域时，它删除了该资源，导致 res1 留下一个悬空指针。当 res1 试图删除其（已被删除的）Resource 时，将导致未定义行为（很可能是崩溃）！
*/