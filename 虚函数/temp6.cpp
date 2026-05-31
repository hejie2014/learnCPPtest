/*
Similar to the previous examples, because the std::vector was declared to be a vector of type Base, when Derived(6) was added to the vector, it was sliced.
与前面的例子类似，由于 `std::vector` 被声明为 `Base` 类型的向量，当 `Derived(6)` 被添加到向量中时，它被切片了。

Fixing this is a little more difficult. Many new programmers try creating a std::vector of references to an object, like this:
解决这个问题稍微困难一些。许多新手程序员尝试创建一个对象引用的 `std::vector`，就像这样：

std::vector<Base&> v{};
Unfortunately, this won’t compile. The elements of std::vector must be assignable, whereas references can’t be reassigned (only initialized).
遗憾的是，这段代码无法编译。std::vector 的元素必须可赋值，而引用无法重新赋值（只能初始化）。

One way to address this is to make a vector of pointers:
解决这个问题的一种方法是使用指针向量
*/

#include <iostream>
#include <vector>

int main()
{
    std::vector<Base *> v{};

    Base b{5}; // b and d can't be anonymous objects
    Derived d{6};

    v.push_back(&b); // add a Base object to our vector
    v.push_back(&d); // add a Derived object to our vector

    // Print out all of the elements in our vector
    for (const auto *element : v)
        std::cout << "I am a " << element->getName() << " with value " << element->getValue() << '\n';

    return 0;
}

/*
This prints:  输出：

I am a Base with value 5
I am a Derived with value 6
which works! A few comments about this. First, nullptr is now a valid option, which may or may not be desirable. Second, you now have to deal with pointer semantics, which can be awkward. But the upside is that using pointers allows us to put dynamically allocated objects in the vector (just don’t forget to explicitly delete them).
这确实可行！关于此方案有几点说明。首先，nullptr 现在成为有效选项，这可能是期望的也可能不是。其次，你需要处理指针语义，这可能会有些棘手。但好处是使用指针允许我们将动态分配的对象放入 vector 中（只是别忘了显式删除它们）。

Another option is to use std::reference_wrapper, which is a class that mimics an reassignable reference:
另一种选择是使用 std::reference_wrapper，这是一个模拟可重新赋值的引用的类：
*/

#include <functional> // for std::reference_wrapper
#include <iostream>
#include <string_view>
#include <vector>

class Base
{
protected:
    int m_value{};

public:
    Base(int value)
        : m_value{value}
    {
    }
    virtual ~Base() = default;

    virtual std::string_view getName() const { return "Base"; }
    int getValue() const { return m_value; }
};

class Derived : public Base
{
public:
    Derived(int value)
        : Base{value}
    {
    }

    std::string_view getName() const override { return "Derived"; }
};

int main()
{
    std::vector<std::reference_wrapper<Base>> v{}; // a vector of reassignable references to Base

    Base b{5}; // b and d can't be anonymous objects
    Derived d{6};

    v.push_back(b); // add a Base object to our vector
    v.push_back(d); // add a Derived object to our vector

    // Print out all of the elements in our vector
    // we use .get() to get our element out of the std::reference_wrapper
    for (const auto &element : v) // element has type const std::reference_wrapper<Base>&
        std::cout << "I am a " << element.get().getName() << " with value " << element.get().getValue() << '\n';

    return 0;
}