#include <cassert> // for assert
#include <cstdint> // for std::int64_t
#include <iostream>

// note: exp must be non-negative
// note: does not perform range/overflow checking, use with caution
constexpr std::int64_t powint(std::int64_t base, int exp)
{
    assert(exp >= 0 && "powint: exp parameter has negative value");

    // Handle 0 case
    if (base == 0)
        return (exp == 0) ? 1 : 0;

    std::int64_t result{1};
    while (exp > 0)
    {
        /*
        将其看做一个二进制如12： 1100；(8 + 4)
        1、低位为0； result不变；exp右移一位，变为110；base:2;(base就是当前的2的幂次方)
         2、低位为0； result不变；exp右移一位，变为11；base:4;
         3、低位为1； result为当前2的幂次方2^4；exp右移一位，变为1；base:8;
         4、低位为1； result乘以base（result=2^4 * 2^8）；exp右移一位，变为0；base:16;结束循环
        */
        if (exp & 1) // if exp is odd
            result *= base;
        exp /= 2;
        // exp >>= 1; // equivalent to exp /= 2;
        base *= base;
    }

    return result;
}

int main()
{
    std::cout << powint(2, 12) << '\n'; // 7 to the 12th power

    return 0;
}