
// 在多个位置声明命名空间块是合法的（无论是跨越多个文件，还是同一文件中的多个位置）。命名空间内的所有声明都被视为命名空间的一部分。
//  circle.h
#ifndef CIRCLE_H
#define CIRCLE_H

namespace BasicMath
{
    constexpr double pi{3.14};
}

#endif
// growth.h
#ifndef GROWTH_H
#define GROWTH_H

namespace BasicMath
{
    // the constant e is also part of namespace BasicMath
    constexpr double e{2.7};
}

#endif

// main.cpp
#include "circle.h" // for BasicMath::pi
#include "growth.h" // for BasicMath::e

#include <iostream>

int main()
{
    std::cout << BasicMath::pi << '\n';
    std::cout << BasicMath::e << '\n';
    /*
    3.14
    2.7
    */
    return 0;
}

/*
标准库广泛使用此功能，因为每个标准库头文件都包含在其头文件内部的 namespace std 块中的声明。否则，整个标准库将不得不定义在一个单独的头文件中！
注意，此功能还意味着您可以为 std 命名空间添加自己的功能。这样做通常会导致未定义的行为，因为 std 命名空间有一个特殊的规则，禁止用户代码进行扩展。
*/