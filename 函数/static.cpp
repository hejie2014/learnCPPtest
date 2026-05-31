#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

int main()
{
    // Print a value and count how many times @print has been called.
    auto print{
        [](auto value)
        {
            static int callCount{0};
            std::cout << callCount++ << ": " << value << '\n';
        }};

    print("hello"); // 0: hello
    print("world"); // 1: world

    print(1); // 0: 1
    print(2); // 1: 2

    print("ding dong"); // 2: ding dong

    return 0;
}
/*
0: hello
1: world
0: 1
1: 2
2: ding dong
In the above example, we define a lambda and then call it with two different parameters (a string literal parameter, and an integer parameter). This generates two different versions of the lambda (one with a string literal parameter, and one with an integer parameter).
在上面的例子中，我们定义了一个 lambda，然后用两个不同的参数（一个字符串字面量参数和一个整型参数）调用它。这会生成两个不同版本的 lambda（一个带有字符串字面量参数，另一个带有整型参数）。

Most of the time, this is inconsequential. However, note that if the generic lambda uses static duration variables, those variables are not shared between the generated lambdas.
大多数情况下，这无关紧要。但请注意，如果泛型 lambda 使用了静态持续时间变量，这些变量不会在生成的 lambda 之间共享。

We can see this in the example above, where each type (string literals and integers) has its own unique count! Although we only wrote the lambda once, two lambdas were generated -- and each has its own version of callCount. To have a shared counter between the two generated lambdas, we’d have to define a global variable or a static local variable outside of the lambda. As you know from previous lessons, both global- and static local variables can cause problems and make it more difficult to understand code. We’ll be able to avoid those variables after talking about lambda captures in the next lesson.
我们可以在上面的例子中看到这一点，每种类型（字符串字面量和整数）都有自己独立的计数！虽然我们只编写了一次 lambda，但实际上生成了两个 lambda——每个都有自己版本的 callCount 。要让这两个生成的 lambda 共享一个计数器，我们需要在 lambda 外部定义一个全局变量或 static 局部变量。正如你在之前的课程中所了解的，全局变量和静态局部变量都可能导致问题，并使代码更难以理解。在下一课讨论 lambda 捕获后，我们将能够避免使用这些变量。
*/
#include <iostream>

int main()
{
    auto divide{[](int x, int y, bool intDivision) { // note: no specified return type
        if (intDivision)
            return x / y; // return type is int
        else
            return static_cast<double>(x) / y; // ERROR: return type doesn't match previous return type
    }};

    std::cout << divide(3, 2, true) << '\n';
    std::cout << divide(3, 2, false) << '\n';

    return 0;
}
#include <iostream>

int main()
{
    // note: explicitly specifying this returns a double
    auto divide{[](int x, int y, bool intDivision) -> double
                {
                    if (intDivision)
                        return x / y; // will do an implicit conversion of result to double
                    else
                        return static_cast<double>(x) / y;
                }};

    std::cout << divide(3, 2, true) << '\n';
    std::cout << divide(3, 2, false) << '\n';

    return 0;
}