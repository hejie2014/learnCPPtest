#include <iostream>

class Accumulator
{
private:
    int m_counter{0};

public:
    int operator()(int i) { return (m_counter += i); }

    void reset() { m_counter = 0; } // optional
};

int main()
{
    Accumulator acc{};
    std::cout << acc(1) << '\n'; // prints 1
    std::cout << acc(3) << '\n'; // prints 4

    Accumulator acc2{};
    std::cout << acc2(10) << '\n'; // prints 10
    std::cout << acc2(20) << '\n'; // prints 30

    return 0;
}
/*
Note that using our Accumulator looks just like making a normal function call, but our Accumulator object is storing an accumulated value.
注意，使用我们的 Accumulator 看起来就像进行普通的函数调用，但我们的 Accumulator 对象正在存储一个累积值。

The nice thing about functors is that we can instantiate as many separate functor objects as we need, and use them all simultaneously. Functors can also have other member functions (e.g. reset()) that do convenient things.
仿函数的好处在于，我们可以根据需要实例化任意多个独立的仿函数对象，并同时使用它们。仿函数还可以包含其他成员函数（例如 reset() ），用于执行便捷操作。
*/