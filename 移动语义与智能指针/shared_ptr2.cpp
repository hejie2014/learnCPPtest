// 我们了解了 std::shared_ptr 如何允许多个智能指针共同拥有同一资源。但在某些情况下，这可能会引发问题。考虑以下场景：两个独立对象中的共享指针分别指向对方对象：

#include <iostream>
#include <memory> // for std::shared_ptr
#include <string>

class Person
{
    std::string m_name;
    std::shared_ptr<Person> m_partner; // initially created empty

public:
    Person(const std::string &name) : m_name(name)
    {
        std::cout << m_name << " created\n";
    }
    ~Person()
    {
        std::cout << m_name << " destroyed\n";
    }

    friend bool partnerUp(std::shared_ptr<Person> &p1, std::shared_ptr<Person> &p2)
    {
        if (!p1 || !p2)
            return false;

        p1->m_partner = p2;
        p2->m_partner = p1;

        std::cout << p1->m_name << " is now partnered with " << p2->m_name << '\n';

        return true;
    }
};

int main()
{
    auto lucy{std::make_shared<Person>("Lucy")};   // create a Person named "Lucy"
    auto ricky{std::make_shared<Person>("Ricky")}; // create a Person named "Ricky"

    partnerUp(lucy, ricky); // Make "Lucy" point to "Ricky" and vice-versa

    return 0;
}

/*
Lucy created
Ricky created
Lucy is now partnered with Ricky

在上述示例中，我们使用 make_shared() 动态分配了两个 Person 对象——“Lucy”和“Ricky”（以确保 lucy 和 ricky 在 main() 结束时被销毁）。随后我们建立了它们的伙伴关系。这将“Lucy”内部的 std::shared_ptr 指向“Ricky”，同时将“Ricky”内部的 std::shared_ptr 指向“Lucy”。共享指针本就是为了共享而设计，因此 lucy 共享指针和 Rick 的 m_partner 共享指针同时指向“Lucy”（反之亦然）是合理的。

And that’s it. No deallocations took place. Uh oh. What happened?
就是这样。没有任何内存被释放。哦豁，发生了什么？

After partnerUp() is called, there are two shared pointers pointing to “Ricky” (ricky, and Lucy’s m_partner) and two shared pointers pointing to “Lucy” (lucy, and Ricky’s m_partner).
在调用 partnerUp() 之后，有两个共享指针指向 "Ricky"（ricky 和 Lucy 的 m_partner），还有两个共享指针指向 "Lucy"（lucy 和 Ricky 的 m_partner）。

At the end of main(), the ricky shared pointer goes out of scope first. When that happens, ricky checks if there are any other shared pointers that co-own the Person “Ricky”. There are (Lucy’s m_partner). Because of this, it doesn’t deallocate “Ricky” (if it did, then Lucy’s m_partner would end up as a dangling pointer). At this point, we now have one shared pointer to “Ricky” (Lucy’s m_partner) and two shared pointers to “Lucy” (lucy, and Ricky’s m_partner).
在 main() 函数结束时，ricky 共享指针首先离开作用域。此时，ricky 会检查是否有其他共享指针共同拥有 "Ricky" 这个 Person 对象。确实存在（Lucy 的 m_partner）。因此，它不会释放 "Ricky"（如果释放了，Lucy 的 m_partner 就会变成悬空指针）。此时，我们有一个指向 "Ricky" 的共享指针（Lucy 的 m_partner）和两个指向 "Lucy" 的共享指针（lucy 和 Ricky 的 m_partner）。

Next the lucy shared pointer goes out of scope, and the same thing happens. The shared pointer lucy checks if there are any other shared pointers co-owning the Person “Lucy”. There are (Ricky’s m_partner), so “Lucy” isn’t deallocated. At this point, there is one shared pointer to “Lucy” (Ricky’s m_partner) and one shared pointer to “Ricky” (Lucy’s m_partner).
接着，lucy 共享指针离开作用域，同样的事情发生了。共享指针 lucy 检查是否有其他共享指针共同拥有 "Lucy" 这个 Person 对象。确实存在（Ricky 的 m_partner），所以 "Lucy" 没有被释放。此时，有一个指向 "Lucy" 的共享指针（Ricky 的 m_partner）和一个指向 "Ricky" 的共享指针（Lucy 的 m_partner）。

Then the program ends -- and neither Person “Lucy” or “Ricky” have been deallocated! Essentially, “Lucy” ends up keeping “Ricky” from being destroyed, and “Ricky” ends up keeping “Lucy” from being destroyed.
然后程序结束——但"Lucy"和"Ricky"这两个 Person 对象都没有被释放！本质上，"Lucy"阻止了"Ricky"被销毁，而"Ricky"也阻止了"Lucy"被销毁。

It turns out that this can happen any time shared pointers form a circular reference.
事实证明，只要共享指针形成循环引用，这种情况就可能发生。

*/

#include <iostream>
#include <memory>
#include <string>

class Person
{
    std::string m_name;
    // 修复：将 shared_ptr 改为 weak_ptr
    std::weak_ptr<Person> m_partner;

public:
    Person(const std::string &name) : m_name(name)
    {
        std::cout << m_name << " created\n";
    }
    ~Person()
    {
        std::cout << m_name << " destroyed\n";
    }

    friend bool partnerUp(std::shared_ptr<Person> &p1, std::shared_ptr<Person> &p2)
    {
        if (!p1 || !p2)
            return false;

        p1->m_partner = p2; // 赋值给 weak_ptr 不会增加引用计数
        p2->m_partner = p1; // 赋值给 weak_ptr 不会增加引用计数

        std::cout << p1->m_name << " is now partnered with " << p2->m_name << '\n';

        return true;
    }
};

int main()
{
    auto lucy{std::make_shared<Person>("Lucy")};
    auto ricky{std::make_shared<Person>("Ricky")};

    partnerUp(lucy, ricky);

    return 0;
}
/*
Lucy created
Ricky created
Lucy is now partnered with Ricky
Ricky destroyed
Lucy destroyed

Functionally, it works almost identically to the problematic example. However, now when ricky goes out of scope, it sees that there are no other std::shared_ptr pointing at “Ricky” (the std::weak_ptr from “Lucy” doesn’t count). Therefore, it will deallocate “Ricky”. The same occurs for lucy.
从功能上看，它的工作方式与有问题的示例几乎完全相同。然而，现在当 `ricky` 离开作用域时，它会发现没有其他 `std::shared_ptr` 指向 "Ricky"（来自 "Lucy" 的 `std::weak_ptr` 不计入在内）。因此，它将释放 "Ricky"。`lucy` 的情况也是如此。
*/

#include <iostream>
#include <memory> // for std::shared_ptr and std::weak_ptr
#include <string>

class Person
{
    std::string m_name;
    std::weak_ptr<Person> m_partner; // note: This is now a std::weak_ptr

public:
    Person(const std::string &name) : m_name(name)
    {
        std::cout << m_name << " created\n";
    }
    ~Person()
    {
        std::cout << m_name << " destroyed\n";
    }

    friend bool partnerUp(std::shared_ptr<Person> &p1, std::shared_ptr<Person> &p2)
    {
        if (!p1 || !p2)
            return false;

        p1->m_partner = p2;
        p2->m_partner = p1;

        std::cout << p1->m_name << " is now partnered with " << p2->m_name << '\n';

        return true;
    }
    /*
    std::weak_ptr 的一个缺点是它不能直接使用（没有 operator->）。要使用 std::weak_ptr，必须先将其转换为 std::shared_ptr，然后才能使用该 std::shared_ptr。将 std::weak_ptr 转换为 std::shared_ptr 时，可以使用 lock()成员函数。以下是上述示例的更新版本，展示了这一用法：
    */
    std::shared_ptr<Person> getPartner() const { return m_partner.lock(); } // use lock() to convert weak_ptr to shared_ptr
    const std::string &getName() const { return m_name; }
};

int main()
{
    auto lucy{std::make_shared<Person>("Lucy")};
    auto ricky{std::make_shared<Person>("Ricky")};

    partnerUp(lucy, ricky);

    auto partner = ricky->getPartner(); // get shared_ptr to Ricky's partner
    std::cout << ricky->getName() << "'s partner is: " << partner->getName() << '\n';

    return 0;
}

/*
Lucy created
Ricky created
Lucy is now partnered with Ricky
Ricky's partner is: Lucy
Ricky destroyed
Lucy destroyed
*/