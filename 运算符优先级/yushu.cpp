#include <cassert> // for assert
#include <cstdint> // for std::int64_t
#include <iostream>
#include <limits> // for std::numeric_limits

// A safer (but slower) version of powint() that checks for overflow
// note: exp must be non-negative
// Returns std::numeric_limits<std::int64_t>::max() if overflow occurs
constexpr std::int64_t powint_safe(std::int64_t base, int exp)
{
    assert(exp >= 0 && "powint_safe: exp parameter has negative value");

    // Handle 0 case
    if (base == 0)
        return (exp == 0) ? 1 : 0;

    std::int64_t result{1};

    // To make the range checks easier, we'll ensure base is positive
    // We'll flip the result at the end if needed
    bool negativeResult{false};
    // 判断base是否为负数，如果是负数则将base取反，并记录结果是否为负数（当exp为奇数时结果为负数）
    if (base < 0)
    {
        base = -base;
        // 判断最低位是否是1，是1，就是奇数，结果为负数；为0 就一定的偶数，还是正数
        negativeResult = (exp & 1);
    }

    while (exp > 0)
    {
        if (exp & 1) // if exp is odd
        {
            // Check if result will overflow when multiplied by base
            /*
        将其看做一个二进制如12： 1100；(8 + 4)
        1、低位为0； result不变；exp右移一位，变为110；base:2;(base就是当前的2的幂次方)
         2、低位为0； result不变；exp右移一位，变为11；base:4;
         3、低位为1； result为当前2的幂次方2^4；exp右移一位，变为1；base:8;
         4、低位为1； result乘以base（result=2^4 * 2^8）；exp右移一位，变为0；base:16;结束循环
        */
            // 如果 result > max / base, 那么 result * base 就会大于 max,发生溢出；
            // 所以需要除于base;而不是检查result > max,怎么判断；那么result *= base;就会发生溢出；同样的道理，base > max / base, 那么 base * base 就会大于 max,发生溢出；
            if (result > std::numeric_limits<std::int64_t>::max() / base)
            {
                std::cerr << "powint_safe(): result overflowed\n";
                return std::numeric_limits<std::int64_t>::max();
            }

            result *= base;
        }

        exp /= 2;

        // If we're done, get out here
        // 提前结束循环
        if (exp <= 0)
            break;

        // The following only needs to execute if we're going to iterate again

        // Check if base will overflow when multiplied by base
        // 与上述一样
        if (base > std::numeric_limits<std::int64_t>::max() / base)
        {
            std::cerr << "powint_safe(): base overflowed\n";
            return std::numeric_limits<std::int64_t>::max();
        }

        base *= base;
    }

    if (negativeResult)
        return -result;

    return result;
}

int main()
{
    std::cout << powint_safe(7, 12) << '\n';  // 7 to the 12th power
    std::cout << powint_safe(70, 12) << '\n'; // 70 to the 12th power (will return the max 64-bit int value)

    return 0;
}