#include <iostream>
#include <cstdint>

int main()
{
std:
    int32_t tmp{INT32_MAX};
    std::int64_t x{tmp + 1};
    //  std::int64_t x{ static_cast<std::int64_t>(tmp) + 1 };
    std::cout << x << std::endl;
    return 0;
}

/*
The user may expect this to evaluate to: 2147483648
用户可能期望它计算为：2147483648
But it actually evaluates to negative value: -2147483648
但实际上它计算为负值：-2147483648
Which is because the initializer of x evalutes to std::int32_t.
这是因为 x 的初始化器求值结果为 std::int32_t。
And after it is evaluted to its final value, only then it gets implicitly converted to std::int64_t.
在它被计算到最终值之后，它才会隐式转换为 std::int64_t。
*/