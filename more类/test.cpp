#include <utility> // for std::pair<T, U>

class Foo
{
private:
    auto m_x{5};           // auto not allowed for non-static members
    std::pair m_v{1, 2.3}; // CTAD not allowed for non-static members

    static inline auto s_x{5};           // auto allowed for static members
    static inline std::pair s_v{1, 2.3}; // CTAD allowed for static members

public:
    Foo() {};
};

int main()
{
    Foo foo{};

    return 0;
}
// 用占位符“auto”声明的非静态数据成员
/*
test.cpp:6:5: error: non-static data member declared with placeholder 'auto'
    6 |     auto m_x{5};           // auto not allowed for non-static members
      |     ^~~~
test.cpp:7:5: error: invalid use of template-name 'std::pair' without an argument list
    7 |     std::pair m_v{1, 2.3}; // CTAD not allowed for non-static members
*/
/*
因为静态成员不属于任何对象，不影响类的内存布局。

静态成员变量：

存储在类的对象之外（全局数据区）

不占用对象的内存空间

不影响 sizeof(Foo) 的大小

不影响成员在对象中的偏移量

所以编译器可以先读完类定义（确定内存布局），再从容地处理静态成员的类型推导，不存在循环依赖问题。
非静态成员变量直接影响类的内存布局，编译器必须在类定义时就知道确切类型，所以禁止 auto 和 CTAD。静态成员变量存储在对象外部，不影响内存布局，所以允许类型推导。这是语言设计上的一个务实取舍。


*/