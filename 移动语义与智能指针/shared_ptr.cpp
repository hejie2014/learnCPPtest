#include <iostream>
#include <memory> // for std::shared_ptr

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    // allocate a Resource object and have it owned by std::shared_ptr
    Resource *res{new Resource};
    std::shared_ptr<Resource> ptr1{res};
    {
        std::shared_ptr<Resource> ptr2{ptr1}; // make another std::shared_ptr pointing to the same thing

        std::cout << "Killing one shared pointer\n";
    } // ptr2 goes out of scope here, but nothing happens

    std::cout << "Killing another shared pointer\n";

    return 0;
} // ptr1 goes out of scope here, and the allocated Resource is destroyed

/*
Resource acquired
Killing one shared pointer
Killing another shared pointer
Resource destroyed

在上述代码中，我们创建了一个动态的 Resource 对象，并设置了一个名为 ptr1 的 std::shared_ptr 来管理它。在嵌套块内部，我们使用拷贝构造函数创建了第二个指向同一 Resource 的 std::shared_ptr（ptr2）。当 ptr2 离开作用域时，Resource 不会被释放，因为 ptr1 仍然指向该 Resource。当 ptr1 离开作用域时，ptr1 发现没有其他 std::shared_ptr 管理该 Resource，于是释放了它。
*/

#include <iostream>
#include <memory> // for std::shared_ptr

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    Resource *res{new Resource};
    std::shared_ptr<Resource> ptr1{res};
    {
        std::shared_ptr<Resource> ptr2{res}; // create ptr2 directly from res (instead of ptr1)

        std::cout << "Killing one shared pointer\n";
    } // ptr2 goes out of scope here, and the allocated Resource is destroyed

    std::cout << "Killing another shared pointer\n";

    return 0;
} // ptr1 goes out of scope here, and the allocated Resource is destroyed again
/*
Resource acquired
Killing one shared pointer
Resource destroyed
Killing another shared pointer
Resource destroyed

The difference here is that we created two std::shared_ptr independently from each other. As a consequence, even though they’re both pointing to the same Resource, they aren’t aware of each other. When ptr2 goes out of scope, it thinks it’s the only owner of the Resource, and deallocates it. When ptr1 later goes out of the scope, it thinks the same thing, and tries to delete the Resource again. Then bad things happen.
这里的区别在于，我们独立创建了两个 std::shared_ptr。因此，尽管它们都指向同一个 Resource，但它们彼此并不知晓。当 ptr2 离开作用域时，它认为自己是 Resource 的唯一所有者，于是释放了它。当 ptr1 随后离开作用域时，它也认为自己是唯一所有者，并试图再次删除该 Resource。于是糟糕的事情发生了。

Fortunately, this is easily avoided: if you need more than one std::shared_ptr to a given resource, copy an existing std::shared_ptr.
幸运的是，这很容易避免：如果你需要多个 `std::shared_ptr` 指向同一资源，只需复制一个已有的 `std::shared_ptr`。
*/

//
#include <iostream>
#include <memory> // for std::shared_ptr

class Resource
{
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
};

int main()
{
    // allocate a Resource object and have it owned by std::shared_ptr
    auto ptr1{std::make_shared<Resource>()};
    {
        auto ptr2{ptr1}; // create ptr2 using copy of ptr1

        std::cout << "Killing one shared pointer\n";
    } // ptr2 goes out of scope here, but nothing happens

    std::cout << "Killing another shared pointer\n";

    return 0;
} // ptr1 goes out of scope here, and the allocated Resource is destroyed