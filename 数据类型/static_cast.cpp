#include <iostream>

// void print(int x)
// {
//     std::cout << x << '\n';
// }

// int main()
// {
//     print(static_cast<int>(5.5)); // explicitly convert double value 5.5 to an int

//     return 0;
// }
/* -128 - 127 ; 0-255
1.有符号--》无符号
   -1；  -1 + 256 = 255(往回进行循环255，254...0)  number + 2^n
2.无符号--》有符号
   255；  255 % 128 = 127； -128 +  127 = -1(往回进行循环-128，...127)  number % 2^n-1； -2^(n-1) + number % 2^(n-1)
*/
int main()
{
    char c{65};
    std::cout << c << '\n';                   // prints A
    std::cout << static_cast<int>(c) << '\n'; // prints 65

    int s{-1};
    std::cout << static_cast<unsigned int>(s) << '\n'; // prints 4294967295

    unsigned int u{4294967295};               // largest 32-bit unsigned int
    std::cout << static_cast<int>(u) << '\n'; // implementation-defined prior to C++20, -1 as of C++20

    unsigned char s2{255};
    std::cout << static_cast<int>(static_cast<char>(s2)) << '\n'; // 255 % 128 =127; -128 + 127 = 127

    unsigned char s3{130};
    std::cout << static_cast<int>(static_cast<char>(s3)) << '\n'; // 130 % 128 =2; -128 + 2 = -126
    return 0;
}
/*
4294967295
-1
-1
-126
*/