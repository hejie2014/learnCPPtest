#include <iostream>

class Foo
{
public:
    explicit Foo() // note: explicit (just for sake of example)
    {
    }

    explicit Foo(int x) // note: explicit
    {
    }
};

Foo getFoo()
{
    // explicit Foo() cases
    return Foo{}; // ok
    return {};    // error: can't implicitly convert initializer list to Foo

    // explicit Foo(int) cases
    return 5;      // error: can't implicitly convert int to Foo
    return Foo{5}; // ok
    // 也许令人惊讶的是， return { 5 } 被认为是一种转换。
    return {5}; // error: can't implicitly convert initializer list to Foo
}

int main()
{
    return 0;
}