// add.h
#ifndef ADD_H
#define ADD_H

namespace BasicMath
{
    // function add() is part of namespace BasicMath
    int add(int x, int y);
}

#endif
// add.cpp
#include "add.h"

namespace BasicMath
{
    // define the function add() inside namespace BasicMath
    int add(int x, int y)
    {
        return x + y;
    }
}
// main.cpp
#include "add.h" // for BasicMath::add()

#include <iostream>

int main()
{
    std::cout << BasicMath::add(4, 3) << '\n';

    return 0;
}
/*
如果对 add() 的前向声明没有放在 namespace BasicMath 内，那么 add() 将声明在全局命名空间中，编译器会抱怨它没有看到对 BasicMath::add(4, 3) 调用的声明。如果函数 add() 的定义不在 namespace BasicMath 内，链接器会抱怨它找不到对 BasicMath::add(4, 3) 调用的匹配定义。
*/