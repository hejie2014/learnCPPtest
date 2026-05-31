#include <iostream>

template <typename T>
class Auto_ptr4
{
    T *m_ptr{};

public:
    Auto_ptr4(T *ptr = nullptr)
        : m_ptr{ptr}
    {
    }

    ~Auto_ptr4()
    {
        delete m_ptr;
    }

    // Copy constructor
    // Do deep copy of a.m_ptr to m_ptr
    Auto_ptr4(const Auto_ptr4 &a)
    {
        m_ptr = new T;
        *m_ptr = *a.m_ptr;
    }

    // Move constructor
    // Transfer ownership of a.m_ptr to m_ptr
    Auto_ptr4(Auto_ptr4 &&a) noexcept
        : m_ptr{a.m_ptr}
    {
        a.m_ptr = nullptr; // we'll talk more about this line below
    }

    // Copy assignment
    // Do deep copy of a.m_ptr to m_ptr
    Auto_ptr4 &operator=(const Auto_ptr4 &a)
    {
        // Self-assignment detection
        if (&a == this)
            return *this;

        // Release any resource we're holding
        delete m_ptr;

        // Copy the resource
        m_ptr = new T;
        *m_ptr = *a.m_ptr;

        return *this;
    }

    // Move assignment
    // Transfer ownership of a.m_ptr to m_ptr
    Auto_ptr4 &operator=(Auto_ptr4 &&a) noexcept
    {
        // Self-assignment detection
        if (&a == this)
            return *this;

        // Release any resource we're holding
        delete m_ptr;

        // Transfer ownership of a.m_ptr to m_ptr
        // 将a.m_ptr赋值给m_ptr；转移所有权
        m_ptr = a.m_ptr;
        a.m_ptr = nullptr; // we'll talk more about this line below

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

Auto_ptr4<Resource> generateResource()
{
    Auto_ptr4<Resource> res{new Resource};
    return res; // this return value will invoke the move constructor
}

int main()
{
    Auto_ptr4<Resource> mainres;
    // 按值返回，是一个右值，调用move构造函数
    mainres = generateResource(); // this assignment will invoke the move assignment

    return 0;
}
/*
移动构造函数和移动赋值运算符很简单。我们不是将源对象（ a ）深拷贝到目标对象（隐式对象），而是简单地移动（窃取）源对象的资源。这涉及将源指针浅拷贝到隐式对象中，然后将源指针设置为空。


he flow of the program is exactly the same as before. However, instead of calling the copy constructor and copy assignment operators, this program calls the move constructor and move assignment operators. Looking a little more deeply:
程序的执行流程与之前完全相同。不过，该程序不再调用拷贝构造函数和拷贝赋值运算符，而是调用移动构造函数和移动赋值运算符。让我们更深入地分析：

Inside generateResource(), local variable res is created and initialized with a dynamically allocated Resource, which causes the first “Resource acquired”.
在 generateResource() 内部，局部变量 res 被创建并用动态分配的 Resource 初始化，这触发了第一次“Resource acquired”。
Res is returned back to main() by value. Res is move constructed into a temporary object, transferring the dynamically created object stored in res to the temporary object. We’ll talk about why this happens below.
Res 通过值返回给 main()。Res 被移动构造到一个临时对象中，将存储在 res 中的动态创建对象转移到临时对象。我们将在下文讨论为什么会发生这种情况。
Res goes out of scope. Because res no longer manages a pointer (it was moved to the temporary), nothing interesting happens here.
Res 离开作用域。由于 res 不再管理指针（它已被移动到临时对象），此处不会发生任何有趣的事情。
The temporary object is move assigned to mainres. This transfers the dynamically created object stored in the temporary to mainres.
临时对象通过移动赋值给 mainres。这将把临时对象中存储的动态创建对象转移给 mainres。
The assignment expression ends, and the temporary object goes out of expression scope and is destroyed. However, because the temporary no longer manages a pointer (it was moved to mainres), nothing interesting happens here either.
赋值表达式结束，临时对象离开表达式作用域并被销毁。然而，由于临时对象不再管理指针（它已被移动到 mainres），此处同样不会发生任何有趣的事情。
At the end of main(), mainres goes out of scope, and our final “Resource destroyed” is displayed.
在 main()函数末尾，mainres 离开作用域，显示最后的"资源已销毁"。
So instead of copying our Resource twice (once for the copy constructor and once for the copy assignment), we transfer it twice. This is more efficient, as Resource is only constructed and destroyed once instead of three times.
因此，我们不是将资源复制两次（一次用于复制构造函数，一次用于复制赋值），而是转移两次。这样效率更高，因为资源只被构造和销毁一次，而不是三次。
*/