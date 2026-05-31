#include <iostream>

template <typename T>
class Auto_ptr1
{
    T *m_ptr{};

public:
    // Pass in a pointer to "own" via the constructor
    Auto_ptr1(T *ptr = nullptr)
        : m_ptr(ptr)
    {
    }

    // The destructor will make sure it gets deallocated
    ~Auto_ptr1()
    {
        delete m_ptr;
    }

    // Overload dereference and operator-> so we can use Auto_ptr1 like m_ptr.
    T &operator*() const { return *m_ptr; }
    /*
    operator-> 是成员访问运算符重载，返回T*，使得可以通过智能指针对象访问对象的成员。例如 Auto_ptr1<MyClass> p(new MyClass); p->someMethod(); 这里 p-> 被解释为 p.operator->() 返回的指针，然后通过这个指针访问成员。C++标准规定，对于重载的operator->，它必须返回一个原始指针，或者返回一个也重载了operator->的对象，最终需要一个原始指针来进行成员访问。这里返回m_ptr（原始指针），所以 p->someMethod() 相当于 (p.operator->())->someMethod()，也就是 m_ptr->someMethod()。
    */

    T *operator->() const { return m_ptr; }
};

// A sample class to prove the above works
class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    Auto_ptr1<Resource> res(new Resource()); // Note the allocation of memory here

    // ... but no explicit delete needed

    // Also note that we use <Resource>, not <Resource*>
    // This is because we've defined m_ptr to have type T* (not T)

    return 0;
} // res goes out of scope here, and destroys the allocated Resource for us