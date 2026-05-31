#include <bitset>
#include <iostream>
// 使用 to_ulong() 成员函数来解释位值的含义，将其解释为一个 long 整数。您可以看到， b4 和 b8 都打印了 4 的值。尽管位数不同，但它们都代表相同的值。这是因为前导零位对解释的整数不贡献任何值。
int main()
{
    std::bitset<4> b4{0b100}; // b4 is 0100
    std::bitset<8> b8{0b100}; // b8 is 0000 0100

    std::cout << "Initial values:\n";
    std::cout << "Bits: " << b4 << ' ' << b8 << '\n';
    std::cout << "Values: " << b4.to_ulong() << ' ' << b8.to_ulong() << "\n\n";

    b4 = ~b4; // flip b4 to 1011
    b8 = ~b8; // flip b8 to 1111 1011

    std::cout << "After bitwise NOT:\n";
    std::cout << "Bits: " << b4 << ' ' << b8 << '\n';
    std::cout << "Values: " << b4.to_ulong() << ' ' << b8.to_ulong() << '\n';

    return 0;
}
/*
Initial values:
Bits: 0100 00000100
Values: 4 4

After bitwise NOT:
Bits: 1011 11111011
Values: 11 251
*/

#include <bitset>
#include <cstdint>
#include <iostream>

int main()
{
    std::uint8_t c{0b00001111};

    std::cout << std::bitset<32>(~c) << '\n';     // incorrect: prints 11111111111111111111111111110000
    std::cout << std::bitset<32>(c << 6) << '\n'; // incorrect: prints 0000000000000000001111000000
    std::uint8_t cneg{~c};                        // error: narrowing conversion from unsigned int to std::uint8_t
    c = ~c;                                       // possible warning: narrowing conversion from unsigned int to std::uint8_t

    return 0;
}
#include <bitset>
#include <cstdint>
#include <iostream>

int main()
{
    std::uint8_t c{0b00001111};

    std::cout << std::bitset<32>(static_cast<std::uint8_t>(~c)) << '\n';     // correct: prints 00000000000000000000000011110000
    std::cout << std::bitset<32>(static_cast<std::uint8_t>(c << 6)) << '\n'; // correct: prints 0000000000000000000011000000
    std::uint8_t cneg{static_cast<std::uint8_t>(~c)};                        // compiles
    c = static_cast<std::uint8_t>(~c);                                       // no warning

    return 0;
}