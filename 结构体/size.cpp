#include <iostream>

struct Foo
{
    short a{};
    int b{};
    double c{};
}; // 2 + 2(padding) + 4 + 8 16
struct Foo2
{
    int b{};
    short a{};
    double c{};
}; // 4 + 2 + 2(padding) + 8 16
struct Foo3
{
    double c{};
    short a{};
    int b{};
}; // 8 + 2 + 2(padding) + 4 16
struct Foo4
{
    short a{};
    double c{};
    int b{};
}; // 2 + 6(padding) + 8 + 4 ==> 20 不是8的倍数，所以是24；

int main()
{
    std::cout << "The size of short is " << sizeof(short) << " bytes\n";
    std::cout << "The size of int is " << sizeof(int) << " bytes\n";
    std::cout << "The size of double is " << sizeof(double) << " bytes\n";

    std::cout << "The size of Foo is " << sizeof(Foo) << " bytes\n";
    std::cout << "The size of Foo is " << sizeof(Foo2) << " bytes\n";

    std::cout << "The size of Foo is " << sizeof(Foo3) << " bytes\n";

    std::cout << "The size of Foo is " << sizeof(Foo4) << " bytes\n";
    /*
  The size of short is 2 bytes
The size of int is 4 bytes
The size of double is 8 bytes
The size of Foo is 16bytes
The size of Foo is 16 bytes
The size of Foo is 16 bytes
The size of Foo is 24 bytes

    */
    return 0;
}