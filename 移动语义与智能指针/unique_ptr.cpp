#include <iostream>
#include <memory>  // for std::unique_ptr
#include <utility> // for std::move

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    // 动态分配一个资源
    std::unique_ptr<Resource> res1{new Resource{}}; // Resource created here
    std::unique_ptr<Resource> res2{};               // Start as nullptr

    std::cout << "res1 is " << (res1 ? "not null\n" : "null\n");
    std::cout << "res2 is " << (res2 ? "not null\n" : "null\n");

    // res2 = res1; // Won't compile: copy assignment is disabled
    // unique_ptr不允许拷贝;因为unique_ptr不允许拷贝，所以不能使用赋值运算符将一个unique_ptr赋值给另一个unique_ptr。但是，unique_ptr提供了移动语义，可以使用std::move函数将一个unique_ptr的所有权转移到另一个unique_ptr。
    // 指针具有唯一性；不能有多个指针指向同一个资源，当一个指针拥有资源时，其他指针不能拥有该资源。
    res2 = std::move(res1); // res2 assumes ownership, res1 is set to null
    /*

    Because std::unique_ptr is designed with move semantics in mind, copy initialization and copy assignment are disabled. If you want to transfer the contents managed by std::unique_ptr, you must use move semantics. In the program above, we accomplish this via std::move (which converts res1 into an r-value, which triggers a move assignment instead of a copy assignment).
由于 std::unique_ptr 在设计上考虑了移动语义，因此复制初始化和复制赋值被禁用。若需转移 std::unique_ptr 所管理的内容，必须使用移动语义。在上述程序中，我们通过 std::move 实现这一点（该函数将 res1 转换为右值，从而触发移动赋值而非复制赋值）。
    */
    std::cout << "Ownership transferred\n";

    std::cout << "res1 is " << (res1 ? "not null\n" : "null\n");
    std::cout << "res2 is " << (res2 ? "not null\n" : "null\n");

    return 0;
} // Resource destroyed here when res2 goes out of scope
/*
Resource acquired
res1 is not null
res2 is null
Ownership transferred
res1 is null
res2 is not null
Resource destroyed
*/

/*
请记住，`std::unique_ptr` 并不总是管理着一个对象——可能是因为它被创建为空（使用默认构造函数或传入 `nullptr` 作为参数），也可能是因为它所管理的资源被移动到了另一个 `std::unique_ptr`。因此，在使用这两个运算符之前，我们应该检查 `std::unique_ptr` 是否确实拥有资源。幸运的是，这很容易：`std::unique_ptr` 具有一个到 `bool` 的转换，如果 `std::unique_ptr` 正在管理资源，则返回 `true`。
*/

#include <iostream>
#include <memory> // for std::unique_ptr

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

std::ostream &operator<<(std::ostream &out, const Resource &)
{
    out << "I am a resource";
    return out;
}

int main()
{
    std::unique_ptr<Resource> res{new Resource{}};

    if (res)                       // use implicit cast to bool to ensure res contains a Resource
        std::cout << *res << '\n'; // print the Resource that res is owning

    return 0;
}