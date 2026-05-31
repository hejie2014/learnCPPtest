// 假设你在编写一个游戏，玩家可以持有 3 种类型的物品：生命药水、火把和箭矢。
/*
在命名空间中定义一个无作用域枚举，用于标识不同类型的物品。定义一个 std::vector 来存储玩家携带的每种物品类型的数量。玩家初始应携带 1 瓶生命药水、5 个火把和 10 支箭。使用断言确保数组具有正确数量的初始化器。
*/

#include <cassert>
#include <iostream>
#include <vector>

// 使用命名空间存储枚举
namespace Items
{
    enum Type
    {
        health_potion,
        torch,
        arrow,
        max_items
    };
}

// Inventory items should have integral quantities, so we don't need a function template here
// 传入一个 vector的引用
int countTotalItems(const std::vector<int> &inventory)
{
    int sum{0};
    for (auto e : inventory)
        sum += e;
    return sum;
}

int main()
{
    std::vector inventory{1, 5, 10};
    // 断言:判断数组大小是否等于枚举的max_items
    assert(std::size(inventory) == Items::max_items); // make sure our inventory has the correct number of initializers

    std::cout << "You have " << countTotalItems(inventory) << " total items\n";

    return 0;
}