// 有符号数和无符号数之间的转换不会改变二进制表示，只会改变数值的解释方式。例如，有符号整数 -15 的二进制表示为 11111111111111111111111111110001 ，与无符号整数 4294967281 的二进制表示相同。

// 提示：有符号值可以是正数或负数，而无符号值始终为正数……

// h/t to reader Donlod for this solution
#include <iostream>

void printBinary(unsigned int n)
{
    if (n > 1) // we only recurse if n > 1, so this is our termination case for n == 0
    {
        printBinary(n / 2);
    }

    std::cout << n % 2;
}

int main()
{
    int x{};
    std::cout << "Enter an integer: ";
    std::cin >> x;
    // 负数转换为无符号整数；  取反 + 1；  0000 0000 ==》 -3 ==. 256 -3 = 252；
    // -128 ~ 127   0 ~  255
    printBinary(static_cast<unsigned int>(x));
}