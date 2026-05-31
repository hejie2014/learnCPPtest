#include <bitset>
#include <iostream>

// "rotl" stands for "rotate left"
std::bitset<4> rotl(std::bitset<4> bits)
{
    // Your code here
    char temp = bits.test(3); // Test the most significant bit
    bits <<= 1;
    bits.set(0, temp);
    return bits;
}
std::bitset<4> rotl(std::bitset<4> bits)
{

    unsigned int leftbit = ((bits >> 3) & 1);
    unsigned int leftbit = (bits & (1 << 3));
    /*
    问题在于 `bits` 是 `std::bitset<4>` 对象，而不是整数类型。`std::bitset` 不能直接用整数位运算的方式操作。
具体来说：
- `bits >> 3` 返回的是一个 `std::bitset<4>` 对象（右移后的位集）
- `(bits >> 3) & 1` 试图用整数 `1` 与 `std::bitset` 对象进行按位与操作，这在类型上不兼容
如果要从 `std::bitset<4>` 中提取第 3 位（最高位），应该使用：
```cpp
bool leftbit = bits.test(3);  // 返回 bool，表示第3位是否为1
```
或者如果一定要用位运算方式，需要先将 `bitset` 转换为整数：
```cpp
unsigned int leftbit = ((bits.to_ulong() >> 3) & 1)
但最简洁的做法就是用 `.test(3)` 方法，这正是代码后面的版本所做的：
```cpp
const bool leftbit{ bits.test(3) };
    */
    bits <<= 1;
    if (leftbit)
        bits |= 1; // set the rightmost bit to a 1
    return bits;
    /*
    return (bits<<1) | (bits>>3);
    */
}
unsigned int rotl(unsigned int bits, unsigned int width)
{
    unsigned int highbit = (bits >> (width - 1)) & 1;
    bits = (bits << 1) | highbit;
    return bits;
}
std::bitset<4> rotl(std::bitset<4> bits)
{
    // keep track of whether the leftmost bit was a 1
    const bool leftbit{bits.test(3)};

    bits <<= 1; // do left shift (which shifts the leftmost bit off the end)

    // if the left bit was a 1
    // 判断第一位是否为1，如果是，则设置位0为1；
    if (leftbit)
        bits.set(0); // set the rightmost bit to a 1

    return bits;
}
int main()
{
    std::bitset<4> bits1{0b0001};
    std::cout << rotl(bits1) << '\n';

    std::bitset<4> bits2{0b1001};
    std::cout << rotl(bits2) << '\n';

    return 0;
}