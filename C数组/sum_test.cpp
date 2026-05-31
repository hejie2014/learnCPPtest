/*
创建一个名为 Potion 的命名空间，其中包含一个名为 Type 的枚举，用于表示药水类型。创建两个 std::array ：一个 int 数组用于存储药水价格，一个 std::string_view 数组用于存储药水名称。

Also write a function named shop() that enumerates through the list of Potions and prints their numbers, names, and cost.
同时编写一个名为 shop() 的函数，该函数遍历 Potions 列表并打印其编号、名称和成本。
*/
#include <array>
#include <iostream>
#include <string_view>

namespace Potion
{
    // 定义一个枚举，用于表示药水类型
    enum Type
    {
        healing,
        mana,
        speed,
        invisibility,
        max_potions
    };
    // 定义一个数组，用于存储枚举值（也就是下标）；以便可以进行for循环
    constexpr std::array types{healing, mana, speed, invisibility}; // An array of our enumerators

    // We could put these in a struct, but since we only have two attributes we'll keep them separate for now
    // We will explicitly define the element type so we don't have to use the sv suffix
    // 定义一个数组，用于存储药水名称
    constexpr std::array<std::string_view, max_potions> name{"healing", "mana", "speed", "invisibility"};
    // 定义一个数组，用于存储药水价格
    constexpr std::array cost{20, 30, 12, 50};
    // 静态断言，用于检查数组的长度是否正确
    static_assert(std::size(types) == max_potions); // ensure 'all' contains the correct number of enumerators
    static_assert(std::size(cost) == max_potions);
    static_assert(std::size(name) == max_potions);
}

void shop()
{
    std::cout << "Here is our selection for today:\n";
    // 遍历枚举值(当做下标)
    for (auto p : Potion::types)
        std::cout << p << ") " << Potion::name[p] << " costs " << Potion::cost[p] << '\n';
}

int main()
{
    shop();

    return 0;
}
/*
创建一个 Player 类来存储玩家的姓名、药水背包和金币。添加罗斯科商店的欢迎和告别文本。获取玩家姓名并随机分配其金币数量。

Use the “Random.h” file in lesson 8.15 -- Global random numbers (Random.h) to make randomization easy.
使用第 8.15 课中的“Random.h”文件——全局随机数（Random.h）来简化随机化操作。

*/
#include <array>
#include <iostream>
#include <string_view>
#include "Random.h"
namespace Potion
{
    // 定义一个枚举，用于表示药水类型
    enum Type
    {
        healing,
        mana,
        speed,
        invisibility,
        max_potions
    };
    // 定义一个数组，用于存储枚举值（也就是下标）；以便可以进行for循环
    constexpr std::array types{healing, mana, speed, invisibility}; // An array of our enumerators

    // We could put these in a struct, but since we only have two attributes we'll keep them separate for now
    // We will explicitly define the element type so we don't have to use the sv suffix
    // 定义一个数组，用于存储药水名称
    constexpr std::array<std::string_view, max_potions> name{"healing", "mana", "speed", "invisibility"};
    // 定义一个数组，用于存储药水价格
    constexpr std::array cost{20, 30, 12, 50};
    // 静态断言，用于检查数组的长度是否正确
    static_assert(std::size(types) == max_potions); // ensure 'all' contains the correct number of enumerators
    static_assert(std::size(cost) == max_potions);
    static_assert(std::size(name) == max_potions);
}
class Player
{
private:
    // 静态常量，用于定义玩家起始金币数量;constexpr可以直接初始化
    static constexpr int s_minStartingGold{80};
    static constexpr int s_maxStartingGold{120};
    // 玩家属性
    std::string m_name{};
    int m_gold{};
    std::array<int, Potion::max_potions> m_inventory{};

public:
    // explicit显示构造函数
    explicit Player(std::string_view name) : m_name{name},
                                             // 获取玩家姓名并随机分配其金币数量
                                             m_gold{Random::get(s_minStartingGold, s_maxStartingGold)}
    {
    }

    int gold() const { return m_gold; }
    // 获取玩家背包内某药水数量
    int inventory(Potion::Type p) const { return m_inventory[p]; }
};
void shop()
{
    std::cout << "Here is our selection for today:\n";
    // 遍历枚举值(当做下标)
    for (auto p : Potion::types)
        std::cout << p << ") " << Potion::name[p] << " costs " << Potion::cost[p] << '\n';
}

int main()
{
    std::cout << "Welcome to Roscoe's potion emporium!\n";
    std::cout << "Enter your name: ";
    // 获取玩家姓名
    std::string name{};
    std::getline(std::cin >> std::ws, name); // read a full line of text into name
    // 创建玩家对象
    Player player{name};

    std::cout << "Hello, " << name << ", you have " << player.gold() << " gold.\n\n";

    shop();

    std::cout << "\nThanks for shopping at Roscoe's potion emporium!\n";

    return 0;
}
/*
Add the ability to purchase potions, handling invalid input (treat any extraneous input as a failure). Print the player’s inventory after they leave. The program should be complete after this step.
添加购买药水的能力，并处理无效输入（将任何无关输入视为失败）。玩家离开后打印其背包。此步骤完成后程序应完整。

Make sure you test for the following cases:
请确保测试以下情况：

User enters an invalid potion number (e.g. ‘d’)
用户输入无效的药水编号（例如‘d’）
User enters a valid potion number but with extraneous input (e.g. 2d, 25)
用户输入了有效的药水编号但带有无关输入（例如 2d , 25 ）

*/
#include <array>
#include <iostream>
#include <string_view>
#include <limits> // for std::numeric_limits
#include "Random.h"
namespace Potion
{
    // 定义一个枚举，用于表示药水类型
    enum Type
    {
        healing,
        mana,
        speed,
        invisibility,
        max_potions
    };
    // 定义一个数组，用于存储枚举值（也就是下标）；以便可以进行for循环
    constexpr std::array types{healing, mana, speed, invisibility}; // An array of our enumerators

    // We could put these in a struct, but since we only have two attributes we'll keep them separate for now
    // We will explicitly define the element type so we don't have to use the sv suffix
    // 定义一个数组，用于存储药水名称
    constexpr std::array<std::string_view, max_potions> name{"healing", "mana", "speed", "invisibility"};
    // 定义一个数组，用于存储药水价格
    constexpr std::array cost{20, 30, 12, 50};
    // 静态断言，用于检查数组的长度是否正确
    static_assert(std::size(types) == max_potions); // ensure 'all' contains the correct number of enumerators
    static_assert(std::size(cost) == max_potions);
    static_assert(std::size(name) == max_potions);
}
class Player
{
private:
    // 静态常量，用于定义玩家起始金币数量;constexpr可以直接初始化
    static constexpr int s_minStartingGold{80};
    static constexpr int s_maxStartingGold{120};
    // 玩家属性
    std::string m_name{};
    int m_gold{};
    // 玩家背包
    std::array<int, Potion::max_potions> m_inventory{};

public:
    // explicit显示构造函数
    explicit Player(std::string_view name) : m_name{name},
                                             // 获取玩家姓名并随机分配其金币数量
                                             m_gold{Random::get(s_minStartingGold, s_maxStartingGold)}
    {
    }

    int gold() const { return m_gold; }
    // 获取玩家背包内某药水数量
    int inventory(Potion::Type p) const { return m_inventory[p]; }

    // returns false if can't afford, true if purchased
    // 购买某类药水;都是根据枚举值获取
    bool buy(Potion::Type type)
    {
        // 检测玩家金币是否充足;不足购买失败
        if (m_gold < Potion::cost[type])
            return false;
        // 购买成功;更新对应金币
        m_gold -= Potion::cost[type];
        // 添加到背包中；数量加1
        ++m_inventory[type];
        return true;
    }
};
// 忽略输入
void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
// 将字符转换为数字
int charNumToInt(char c)
{
    return c - '0';
}

// 获取玩家选择并处理；返回一个枚举值
Potion::Type whichPotion()
{
    std::cout << "Enter the number of the potion you'd like to buy, or 'q' to quit: ";
    char input{};
    while (true)
    {
        std::cin >> input;
        // 获取输入失败
        if (!std::cin)
        {
            // 恢复输入
            std::cin.clear(); // put us back in 'normal' operation mode
            // 清空输入缓冲区
            ignoreLine(); // and remove the bad input
            continue;
        }

        // If there is extraneous input, treat as failure case
        // 输入无关字符，则返回失败;输入不止一个字符
        if (!std::cin.eof() && std::cin.peek() != '\n')
        {
            std::cout << "I didn't understand what you said.  Try again: ";
            ignoreLine(); // ignore any extraneous input
            continue;
        }
        // 结束输入；返回Potion::max_potions
        if (input == 'q')
            return Potion::max_potions;

        // Convert the char to a number and see if it's a valid potion selection
        // 转换为数字并检查是否是有效的药水选择；需要显示转为枚举类型
        int val{charNumToInt(input)};
        if (val >= 0 && val < Potion::max_potions)
            return static_cast<Potion::Type>(val);

        // It wasn't a valid potion selection
        std::cout << "I didn't understand what you said.  Try again: ";
        ignoreLine();
    }
}

void shop(Player &player)
{
    while (true)
    {
        std::cout << "Here is our selection for today:\n";
        // 遍历枚举值(当做下标)
        for (auto p : Potion::types)
            std::cout << p << ") " << Potion::name[p] << " costs " << Potion::cost[p] << '\n';
        // 获取玩家选择
        Potion::Type which{whichPotion()};
        // 玩家选择为Potion::max_potions时结束
        if (which == Potion::max_potions)
            return;
        // 判断是否购买成功
        bool success{player.buy(which)};
        // 提示玩家信息
        if (!success)
            std::cout << "You can not afford that.\n\n";
        else
            std::cout << "You purchased a potion of " << Potion::name[which] << ".  You have " << player.gold() << " gold left.\n\n";
    }
}
// 打印玩家背包
void printInventory(Player &player)
{
    std::cout << "Your inventory contains: \n";
    // 遍历枚举值(当做下标)；打印背包内某药水数量
    for (auto p : Potion::types)
    {
        // 背包内某药水数量大于0;就显示
        if (player.inventory(p) > 0)
            std::cout << player.inventory(p) << "x potion of " << Potion::name[p] << '\n';
    }
    // 显示玩家金币
    std::cout << "You escaped with " << player.gold() << " gold remaining.\n";
}
int main()
{
    std::cout << "Welcome to Roscoe's potion emporium!\n";
    std::cout << "Enter your name: ";
    // 获取玩家姓名
    std::string name{};
    std::getline(std::cin >> std::ws, name); // read a full line of text into name
    // 创建玩家对象
    Player player{name};

    std::cout << "Hello, " << name << ", you have " << player.gold() << " gold.\n\n";
    // 购买药品
    shop(player);

    std::cout << '\n';
    // 显示背包内容
    printInventory(player);

    std::cout << "\nThanks for shopping at Roscoe's potion emporium!\n";

    return 0;
}