#include <iostream>

struct Foo
{
    int a{};
    int b{};
    int c{};
};

std::ostream &operator<<(std::ostream &out, const Foo &f)
{
    out << f.a << ' ' << f.b << ' ' << f.c;
    return out;
}

int main()
{
    Foo foo{1, 2, 3};

    Foo x = foo; // copy-initialization
    Foo y(foo);  // direct-initialization
    Foo z{foo};  // direct-list-initialization
                 // （拷贝初始化、直接初始化或直接列表初始化）
    std::cout << x << '\n';
    std::cout << y << '\n';
    std::cout << z << '\n';

    return 0;
}