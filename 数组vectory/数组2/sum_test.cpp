#include <array>
#include <iostream>
#include <string_view>

namespace Items
{
    enum class Type : std::size_t
    {
        health_potion,
        torch,
        arrow,
        max_items #include<array>
#include <iostream>
#include <string_view>

        // 物品系统命名空间，定义了物品类型和相关信息
        namespace Items{
            // 物品类型枚举，使用std::size_t作为底层类型
            enum class Type : std::size_t{
                health_potion,
                torch,
                arrow,
                max_items};

            // 物品信息结构体，存储物品的单数和复数形式名称
            struct Info{
                std::string_view singular;
                std::string_view plural;};

    // 预定义的物品信息数组，包含所有物品类型的单复数名称
    constexpr std::array infos{
        Info{"health potion", "health potions"},
        Info{"torch", "torches"},
        Info{"arrow", "arrows"}};
}

// 库存类型定义：使用std::array存储每种物品的数量，数组大小由物品类型数量决定
using Inventory = std::array<int,
                             static_cast<std::size_t>(Items::Type::max_items)>;

/**
 * @brief 打印指定类型物品的数量信息
 *
 * 根据物品数量自动选择使用单数或复数形式显示物品名称
 *
 * @param inv 库存数组，包含各种物品的数量
 * @param type 要打印的物品类型
 */
void printItem(const Inventory &inv, Items::Type type)
{
    // 将枚举类型转换为数组索引，并获取对应物品的数量
    auto index = static_cast<std::size_t>(type);
    auto quantity = inv[index];

    // 获取物品类型对应的信息（单复数名称）
    const auto &info = Items::infos[index];

    // 根据数量选择单数或复数形式，输出物品信息
    std::cout << "You have "
              << quantity
              << ' '
              << (quantity == 1
                      ? info.singular
                      : info.plural)
              << '\n';
}
}
;

struct Info
{
    std::string_view singular;
    std::string_view plural;
};

constexpr std::array infos{
    Info{"health potion", "health potions"},
    Info{"torch", "torches"},
    Info{"arrow", "arrows"}};
}

using Inventory = std::array<int,
                             static_cast<std::size_t>(Items::Type::max_items)>;

void printItem(const Inventory &inv, Items::Type type)
{
    auto index = static_cast<std::size_t>(type);
    auto quantity = inv[index];

    const auto &info = Items::infos[index];

    std::cout << "You have "
              << quantity
              << ' '
              << (quantity == 1
                      ? info.singular
                      : info.plural)
              << '\n';
}