#include <iostream>

class Something
{
    int m_x{};

public:
    Something(int x)
        : m_x{x}
    {
        std::cout << "Normal constructor\n";
    }

    Something(const Something &s)
        : m_x{s.m_x}
    {
        std::cout << "Copy constructor\n";
    }

    void print() const { std::cout << "Something(" << m_x << ")\n"; }
};

int main()
{
    Something s{Something{5}}; // focus on this line
    s.print();

    return 0;
}
/*
在上面的变量 s 初始化中，我们首先构造一个临时对象 Something ，用值 5 进行初始化（这使用了 Something(int) 构造函数）。然后这个临时对象被用来初始化 s 。由于临时对象和 s 具有相同的类型（它们都是 Something 对象），通常这里会调用 Something(const Something&) 拷贝构造函数，将临时对象中的值复制到 s 中。最终结果是 s 被初始化为值 5 。
在不进行任何优化的情况下，上述程序将输出：
Normal constructor
Copy constructor
Something(5)
然而，这个程序的效率并不必要地低下，因为我们不得不进行两次构造函数调用：一次调用 Something(int) ，另一次调用 Something(const Something&) 。请注意，上述操作的最终结果与直接编写以下代码相同：

Something s { 5 }; // only invokes Something(int), no copy constructor
This version produces the same result, but is more efficient, as it only makes a call to Something(int) (no copy constructor is needed).
此版本产生相同的结果，但效率更高，因为它仅调用 Something(int) （无需拷贝构造函数）。
Copy elision  复制省略

Since the compiler is free to rewrite statements to optimize them, one might wonder if the compiler can optimize away the unnecessary copy and treat Something s { Something{5} }; as if we had written Something s { 5 } in the first place.
由于编译器可以自由重写语句以进行优化，你可能会好奇编译器是否能优化掉不必要的复制，并直接将 ` Something s { Something{5} }; ` 视为我们最初编写 ` Something s { 5 } ` 的情况。

The answer is yes, and the process of doing so is called copy elision. Copy elision is a compiler optimization technique that allows the compiler to remove unnecessary copying of objects. In other words, in cases where the compiler would normally call a copy constructor, the compiler is free to rewrite the code to avoid the call to the copy constructor altogether. When the compiler optimizes away a call to the copy constructor, we say the constructor has been elided.
答案是肯定的，这一过程被称为复制省略。复制省略是一种编译器优化技术，允许编译器移除不必要的对象复制。换句话说，在编译器通常会调用复制构造函数的情况下，编译器可以自由地重写代码，从而完全避免调用复制构造函数。当编译器优化掉对复制构造函数的调用时，我们称该构造函数已被省略。

Unlike other types of optimization, copy elision is exempt from the “as-if” rule. That is, copy elision is allowed to elide the copy constructor even if the copy constructor has side effects (such as printing text to the console)! This is why copy constructors should not have side effects other than copying -- if the compiler elides the call to the copy constructor, the side effects won’t execute, and the observable behavior of the program will change!
与其他类型的优化不同，复制省略不受“仿佛”规则的约束。也就是说，即使复制构造函数有副作用（例如向控制台输出文本），也允许省略复制构造函数！这就是为什么复制构造函数除了复制之外不应有其他副作用——如果编译器省略了对复制构造函数的调用，这些副作用将不会执行，程序的可观察行为也会发生改变！
*/