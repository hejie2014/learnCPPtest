#include <iostream>
#include <memory>  // for std::unique_ptr
#include <utility> // for std::move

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

// This function takes ownership of the Resource, which isn't what we want
void takeOwnership(std::unique_ptr<Resource> res)
{
    if (res)
        std::cout << *res << '\n';
} // the Resource is destroyed here

int main()
{
    auto ptr{std::make_unique<Resource>()};

    //    takeOwnership(ptr); // This doesn't work, need to use move semantics
    takeOwnership(std::move(ptr)); // ok: use move semantics

    std::cout << "Ending program\n";

    return 0;
}
/*
Resource acquired
I am a resource
Resource destroyed
Ending program

如果你希望函数接管指针内容的所有权，请按值传递 std::unique_ptr。请注意，由于复制语义已被禁用，你需要使用 std::move 来实际传递该变量。

ote that in this case, ownership of the Resource was transferred to takeOwnership(), so the Resource was destroyed at the end of takeOwnership() rather than the end of main().
注意，在此例中，Resource 的所有权已转移至 takeOwnership()，因此 Resource 在 takeOwnership()结束时被销毁，而非 main()结束时。

However, most of the time, you won’t want the function to take ownership of the resource.
然而，大多数情况下，你并不希望函数接管资源的所有权。

Although you can pass a std::unique_ptr by const reference (which will allow the function to use the object without assuming ownership), it’s better to just pass the resource itself (by pointer or reference, depending on whether null is a valid argument). This allows the function to remain agnostic of how the caller is managing its resources.
尽管可以通过常量引用传递 `std::unique_ptr`（这样函数可以使用对象而不获取所有权），但更好的做法是直接传递资源本身（通过指针或引用，具体取决于空值是否为有效参数）。这样可以使函数无需关心调用方如何管理其资源。

To get a raw pointer from a std::unique_ptr, you can use the get() member function:
要从 std::unique_ptr 获取原始指针，可以使用 get()成员函数：
*/

#include <memory> // for std::unique_ptr
#include <iostream>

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

// The function only uses the resource, so we'll accept a pointer to the resource, not a reference to the whole std::unique_ptr<Resource>
void useResource(const Resource *res)
{
    if (res)
        std::cout << *res << '\n';
    else
        std::cout << "No resource\n";
}

// 主函数，程序的入口点
int main()
{
    // 使用auto关键字和std::make_unique创建一个Resource类型的独占智能指针
    auto ptr{std::make_unique<Resource>()};
    // 使用get()成员函数获取原始指针，并将其传递给useResource函数
    useResource(ptr.get()); // note: get() used here to get a pointer to the Resource

    std::cout << "Ending program\n";

    return 0;
} // The Resource is destroyed here

/*
Resource acquired
I am a resource
Ending program
Resource destroyed


*/