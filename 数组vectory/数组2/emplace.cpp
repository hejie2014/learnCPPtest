#include <iostream>
#include <string>
#include <string_view>
#include <vector>

class Foo
{
private:
    std::string m_a{};
    int m_b{};

public:
    Foo(std::string_view a, int b)
        : m_a{a}, m_b{b}
    {
    }

    explicit Foo(int b)
        : m_a{}, m_b{b} {};
};

int main()
{
    // 数组元素是Foo类
    std::vector<Foo> stack{};

    // When we already have an object, push_back and emplace_back are similar in efficiency
    Foo f{"a", 2};
    stack.push_back(f); // prefer this one
    stack.emplace_back(f);

    // When we need to create a temporary object to push, emplace_back is more efficient
    // { "a", 2 } 创建一个临时对象；调用Foo(std::string_view a, int b)
    stack.push_back({"a", 2});  // creates a temporary object, and then copies it into the vector
    stack.emplace_back("a", 2); // forwards the arguments so the object can be created directly in the vector (no copy made)

    // push_back won't use explicit constructors, emplace_back will
    // { 2 } 创建一个临时对象；编译失败；oo(int) is 是显示的构造函数
    stack.push_back({2}); // compile error: Foo(int) is explicit
    // stack.push_back(Foo{2})
    // stack.push_back(static_cast<Foo>(2));
    stack.emplace_back(2); // ok 、； explicit Foo(int b)

    return 0;
}