
#include <iostream>

namespace Foo::Goo
{
    int add(int x, int y)
    {
        return x + y;
    }
}

int main()
{
    namespace Active = Foo::Goo; // active now refers to Foo::Goo

    std::cout << Active::add(1, 2) << '\n'; // This is really Foo::Goo::add()

    return 0;
} // The Active alias ends here

// 命名空间别名的一个优点：如果您想将 Foo::Goo 中的功能移动到不同的位置，只需更新 Active 别名以反映新的目的地，而无需找到并替换每个 Foo::Goo 实例

#include <iostream>

namespace Foo::Goo
{
}

namespace V2
{
    int add(int x, int y)
    {
        return x + y;
    }
}

int main()
{
    namespace Active = V2; // active now refers to V2
    // 我们使用的是active这个别名；执行不同的函数取决于active的别名指向哪里
    std::cout << Active::add(1, 2) << '\n'; // We don't have to change this

    return 0;
}