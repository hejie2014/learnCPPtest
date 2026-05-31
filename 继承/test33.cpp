#include "Random.h" // https://www.learncpp.com/cpp-tutorial/global-random-numbers-random-h/
#include <array>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

// 创建一个药水类，用于表示游戏中的药水
class Potion
{
public:
    // All possible types of potions
    // 所有可能的药水类型
    enum Type
    {
        health,
        strength,
        poison,

        // For random potion generation
        max_type
    };
    // 药水的大小
    enum Size
    {
        small,
        medium,
        large,

        max_size
    };

private:
    // 药水的类型和大小
    Type m_type{};
    Size m_size{};

public:
    // 默认构造函数
    Potion(Type type, Size size)
        : m_type{type},
          m_size{size}
    {
    }
    // 获取药水的类型
    Type getType() const { return m_type; }
    // 获取药水的大小
    Size getSize() const { return m_size; }

    // The names of potions are compile-time literals, we can
    // return a std::string_view.
    // 药水的名称是编译时常量，我们可以返回一个 std::string_view。
    static std::string_view getPotionTypeName(Type type)
    {
        // 根据枚举值类型返回药水的名称
        static constexpr std::string_view names[]{
            "Health",
            "Strength",
            "Poison"};

        return names[type];
    }
    // 根据枚举值返回药水的大小名称
    static std::string_view getPotionSizeName(Size size)
    {
        static constexpr std::string_view names[]{
            "Small",
            "Medium",
            "Large"};

        return names[size];
    }

    std::string getName() const
    {
        // We use a std::stringstream, but this could also be solved using
        // std::string.
        // We first used std::stringstream in lesson 7.13.
        // 我们使用 std::stringstream;组合药水的类型和大小名称，并返回一个字符串
        std::stringstream result{};

        result << getPotionSizeName(getSize()) << " potion of " << getPotionTypeName(getType());

        // We can extract the string from an std::stringstream by using the str()
        // member function.
        // 我们使用 str() 成员函数从 std::stringstream 中提取字符串。
        return result.str();
    }
    // 随机生成药水
    static Potion getRandomPotion()
    {
        return Potion{
            static_cast<Type>(Random::get(0, max_type - 1)),
            static_cast<Size>(Random::get(0, max_size - 1))};
    }
};

/**
 * @class Creature
 * @brief 表示游戏中的生物类，包含生物的基本属性和行为
 */
class Creature
{
protected:
    std::string m_name; // 生物的名称
    char m_symbol{};    // 生物的符号表示
    int m_health{};     // 生物的生命值
    int m_damage{};     // 生物造成的伤害值
    int m_gold{};       // 生物拥有的金币数量

public:
    // 默认构造函数
    Creature(std::string_view name, char symbol, int health, int damage, int gold)
        : m_name{name}, m_symbol{symbol}, m_health{health}, m_damage{damage}, m_gold{gold}
    {
    }
    // 提供一个外部接口，用于获取信息
    const std::string &getName() const { return m_name; }
    char getSymbol() const { return m_symbol; }
    int getHealth() const { return m_health; }
    int getDamage() const { return m_damage; }
    int getGold() const { return m_gold; }

    // 函数：减少生命值
    // 参数：health - 要减少的生命值数量
    // 功能：将当前生命值(m_health)减少指定的数值
    void reduceHealth(int health) { m_health -= health; }
    // 函数：判断生物是否死亡
    bool isDead() const { return m_health <= 0; }
    // 函数：增加金币
    void addGold(int gold) { m_gold += gold; }
};

// 玩家类，继承自 Creature
class Player : public Creature
{
private:
    int m_level{1};

public:
    // 构造函数，玩家有一个自定义名称（由用户输入），使用符号‘@’，拥有 10 点生命值，初始造成 1 点伤害，且没有金币
    Player(std::string_view name)
        : Creature{name, '@', 10, 1, 0}
    {
    }

    // 函数：增加等级和伤害
    void levelUp()
    {
        ++m_level;
        ++m_damage;
    }

    // Applies a potion's effect to the player
    // 应用药水的效果到玩家身上
    void drinkPotion(const Potion &potion)
    {
        // 获取药水的类型
        switch (potion.getType())
        {
        case Potion::health:
            // Only a health potion's size affects its power. All other
            // potions are independent of size.
            // 根据药水的大小，增加不同的生命值
            m_health += ((potion.getSize() == Potion::large) ? 5 : 2);
            break;

        case Potion::strength: // 根据药水，增加不同的伤害值
            ++m_damage;
            break;
        case Potion::poison: // 根据药水，减少不同的生命值
            reduceHealth(1);
            break;
            // Handle max_type to silence the compiler warning. Don't use default:
            // because we want the compiler to warn us if we add a new potion but
            // forget to implement its effect.
        case Potion::max_type:
            break;
        }
    }

    // 获取用户等级
    int getLevel() const { return m_level; }
    // 判断玩家是否胜利
    bool hasWon() const { return m_level >= 20; }
};

/**
 * @brief Monster类，继承自Creature类，表示游戏中的怪物
 */
class Monster : public Creature
{
public:
    // 怪物的类型枚举
    enum Type
    {
        dragon,   ///< 龙类型
        orc,      ///< 兽人类型
        slime,    ///< 史莱姆类型
        max_types ///< 怪物类型的最大数量
    };

private:
    // 静态数组，存储不同类型的怪物数据;怪物数据仍然继承与Creature
    inline static Creature monsterData[]{
        Creature{"dragon", 'D', 20, 4, 100},
        Creature{"orc", 'o', 4, 2, 25},
        Creature{"slime", 's', 1, 1, 10}};
    // 静态断言，确保数组大小与枚举值数量匹配
    static_assert(std::size(monsterData) == max_types);

public:
    // 构造函数，根据不用的怪物枚举类型初始化怪物数据
    Monster(Type type)
        : Creature{monsterData[type]}
    {
    }

    // 函数：随机选择一个怪物类型;返回一个Monster对象
    static Monster getRandomMonster()
    {
        // 随机选择一个怪物类型
        int num{Random::get(0, max_types - 1)};
        // 使用static_cast<Type>将int转换为Type
        return Monster{static_cast<Type>(num)};
    }
};

// We moved this out of attackMonster() to keep the function shorter.
// 处理玩家杀死怪物后;是否决定喝药水；player - 玩家对象(会改变);monster - 怪物对象(不改变const)
void onMonsterKilled(Player &player, const Monster &monster)
{
    // 打印玩家杀死怪物的信息
    std::cout << "You killed the " << monster.getName() << ".\n";
    // 玩家升级
    player.levelUp();
    std::cout << "You are now level " << player.getLevel() << ".\n";
    std::cout << "You found " << monster.getGold() << " gold.\n";
    player.addGold(monster.getGold());

    // 30% chance of finding a potion
    // 有30%的几率掉落药水
    constexpr int potionChance{30};
    if (Random::get(1, 100) <= potionChance)
    {
        // Generate a random potion
        //  生成一个随机药水
        auto potion{Potion::getRandomPotion()};

        std::cout << "You found a mythical potion! Do you want to drink it? [y/n]: ";
        // 提示玩家是否喝药水
        char choice{};
        std::cin >> choice;
        // 如果玩家选择喝药水;则执行
        if (choice == 'Y' || choice == 'y')
        {
            // Apply the effect
            // 应用药水效果
            player.drinkPotion(potion);
            // Reveal the potion type and size
            // 提示玩家药水的类型和大小
            std::cout << "You drank a " << potion.getName() << ".\n";
        }
    }
}

// This function handles the player attacking the monster
// 处理玩家攻击怪物的函数
void attackMonster(Player &player, Monster &monster)
{
    // If the player is dead, we can't attack the monster
    // 先判断玩家是否死亡，如果死亡则不能攻击怪物
    if (player.isDead())
        return;

    // 打印玩家攻击怪物的信息
    std::cout << "You hit the " << monster.getName() << " for " << player.getDamage() << " damage.\n";

    // Reduce the monster's health by the player's damage
    // 根据玩家的伤害减少怪物的生命值
    monster.reduceHealth(player.getDamage());

    // If the monster is now dead, level the player up
    // 判断怪物是否死亡； 如果怪物已经死亡，则升级玩家
    if (monster.isDead())
    {
        // Reward the player
        // 怪物死亡后执行
        // 喝药水的动作建立在玩家杀死怪物之后；
        onMonsterKilled(player, monster);
    }
}

// This function handles the monster attacking the player
// 处理怪物攻击玩家的函数
void attackPlayer(const Monster &monster, Player &player)
{
    // If the monster is dead, it can't attack the player
    // 判断怪物是否死亡，如果死亡则不能攻击玩家
    if (monster.isDead())
        return;

    // Reduce the player's health by the monster's damage
    // 根据怪物的伤害减少玩家的生命值
    player.reduceHealth(monster.getDamage());
    // 提示怪物攻击玩家
    std::cout << "The " << monster.getName() << " hit you for " << monster.getDamage() << " damage.\n";
}

// This function handles the entire fight between a player and a randomly generated monster
// 负责处理玩家与单个怪物之间的战斗，包括询问玩家想要做什么，以及处理逃跑或战斗的情况。
void fightMonster(Player &player)
{
    // First randomly generate a monster
    // 首先随机生成一个怪物
    Monster monster{Monster::getRandomMonster()};
    // 提示玩家遇到了什么怪物
    std::cout << "You have encountered a " << monster.getName() << " (" << monster.getSymbol() << ").\n";

    // While the monster isn't dead and the player isn't dead, the fight continues
    // 当怪物和玩家都未死亡时，战斗继续
    while (!monster.isDead() && !player.isDead())
    {
        std::cout << "(R)un or (F)ight: " << player.getHealth() << "/" << " HP "
                  << player.getDamage() << " damage\n";
        std::cout << "Run or Fight? : ";
        char input{};
        // 获取用户输入
        std::cin >> input;
        // 如果用户输入的是r或R，则尝试逃跑
        if (input == 'R' || input == 'r')
        {
            // 50% chance of fleeing successfully
            // 生成一个1到2之间的随机数，如果等于1，则成功逃跑
            if (Random::get(1, 2) == 1)
            {
                std::cout << "You successfully fled.\n";
                return; // success ends the encounter
            }
            else // 逃跑失败
            {
                // Failure to flee gives the monster a free attack on the player
                // 逃跑失败，怪物对玩家进行一次攻击
                std::cout << "You failed to flee.\n";
                attackPlayer(monster, player);
                continue;
            }
        }
        // 如果用户输入的是F或f，则尝试攻击怪物
        if (input == 'F' || input == 'f')
        {
            // Player attacks first, monster attacks second
            // 玩家先攻击，怪物后攻击
            // 内部都会判断是否死亡；才进行攻击
            attackMonster(player, monster);
            attackPlayer(monster, player);
        }
    }
}

int main()
{
    // 提示玩家输入昵称
    std::cout << "Enter your name: ";
    std::string playerName;
    std::cin >> playerName;
    // 根据name； 创建一个玩家对象
    Player player{playerName};
    std::cout << "Welcome, " << player.getName() << '\n';

    // If the player isn't dead and hasn't won yet, the game continues
    // 如果玩家未死亡且未获胜，则游戏继续
    while (!player.isDead() && !player.hasWon())
        // 调用函数，处理玩家与单个怪物之间的战斗
        fightMonster(player);

    // At this point, the player is either dead or has won
    // 到这里，玩家要么死亡，要么获胜
    // 提示玩家游戏结束，并显示玩家是否死亡，以及玩家的等级和金币数量
    if (player.isDead())
    {
        std::cout << "You died at level " << player.getLevel() << " and with " << player.getGold() << " gold.\n";
        std::cout << "Too bad you can't take it with you!\n";
    }
    else
    {
        std::cout << "You won the game with " << player.getGold() << " gold!\n";
    }

    return 0;
}