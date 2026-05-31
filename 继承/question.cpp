/*
Challenge time! The following quiz question is more difficult and lengthy. We’re going to write a simple game where you fight monsters. The goal of the game is to collect as much gold as you can before you die or get to level 20.
挑战时间！以下的测验题目更难也更长。我们将编写一个简单的游戏，玩家可以与怪物战斗。游戏的目标是在你死亡或达到 20 级之前，尽可能多地收集金币。

Our program is going to consist of 3 classes: a Creature class, a Player class, and a Monster class. Player and Monster both inherit from Creature.
我们的程序将由三个类组成：Creature 类、Player 类和 Monster 类。Player 和 Monster 都继承自 Creature。

a) First create the Creature class. Creatures have 5 attributes: A name (std::string), a symbol (a char), an amount of health (int), the amount of damage they do per attack (int), and the amount of gold they are carrying (int). Implement these as class members. Write a full set of getters (a get function for each member). Add three other functions: void reduceHealth(int) reduces the Creature’s health by an integer amount. bool isDead() returns true when the Creature’s health is 0 or less. void addGold(int) adds gold to the Creature.
a) 首先创建 Creature 类。生物具有 5 个属性：名字（std::string）、符号（char）、生命值（int）、每次攻击造成的伤害（int）以及携带的金币数量（int）。将这些作为类成员实现。编写一套完整的 getter 函数（每个成员一个 get 函数）。另外添加三个函数：void reduceHealth(int) 用于将生物的生命值减少一个整数；bool isDead() 当生物的生命值为 0 或更小时返回 true；void addGold(int) 用于给生物增加金币。
*/
#include <iostream>
#include <string>
#include <string_view> // Requires C++17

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

int main()
{
    Creature o{"orc", 'o', 4, 2, 10};
    o.addGold(5);
    o.reduceHealth(1);
    std::cout << "The " << o.getName() << " has " << o.getHealth() << " health and is carrying " << o.getGold() << " gold.\n";

    return 0;
}

/*
b) 现在我们将创建 Player 类。Player 类继承自 Creature。Player 具有一个额外的成员，即玩家的等级，起始值为 1。玩家有一个自定义名称（由用户输入），使用符号‘@’，拥有 10 点生命值，初始造成 1 点伤害，且没有金币。编写一个名为 levelUp() 的函数，增加玩家的等级和伤害各 1。同时为 level 成员编写一个 getter。最后，编写一个名为 hasWon() 的函数，如果玩家已达到 20 级，则返回 true。
*/

#include <iostream>
#include <string>
#include <string_view> // Requires C++17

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
    // 获取用户等级
    int getLevel() const { return m_level; }
    // 判断玩家是否胜利
    bool hasWon() const { return m_level >= 20; }
};

int main()
{
    std::cout << "Enter your name: ";
    std::string playerName;
    std::cin >> playerName;

    Player p{playerName};
    std::cout << "Welcome, " << p.getName() << ".\n";

    std::cout << "You have " << p.getHealth() << " health and are carrying " << p.getGold() << " gold.\n";

    return 0;
}

/*
Next up is the Monster class. Monster also inherits from Creature. Monsters have no non-inherited member variables.
c) 接下来是 Monster 类。Monster 也继承自 Creature。Monster 没有非继承的成员变量。

First, write an empty Monster class inheriting from Creature, and then add an enum inside the Monster class named Type that contains enumerators for the 3 monsters that we’ll have in this game: dragon, orc, and slime (you’ll also want a max_types enumerator, as that will come in handy in a bit).
首先，编写一个继承自 Creature 的空 Monster 类，然后在 Monster 类内部添加一个名为 Type 的枚举，包含我们在这个游戏中将要出现的三种怪物的枚举值： dragon 、 orc 和 slime （你还需要一个 max_types 枚举值，因为稍后会用到）。
*/
class Monster : public Creature
{
public:
    enum Type
    {
        dragon,
        orc,
        slime,
        max_types
    };
};

#include <iostream>
#include <string>
#include <string_view> // Requires C++17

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
};

int main()
{
    // 创建一个兽类型的怪物；Monster::Type::orc 是枚举值
    Monster m{Monster::Type::orc};
    std::cout << "A " << m.getName() << " (" << m.getSymbol() << ") was created.\n";

    return 0;
}

/*
e) Finally, add a static function to Monster named getRandomMonster(). This function should pick a random number from 0 to max_types-1 and return a monster (by value) with that Type (you’ll need to static_cast the int to a Type to pass it to the Monster constructor).
最后，为怪物添加一个名为 getRandomMonster() 的 static 函数。该函数应从 0 }}到 max_types-1 之间随机选择一个数字，并返回一个具有该 Type 的怪物（按值传递）（你需要将 int }}转换为 Type ，以便传递给 Monster 构造函数）。
*/

#include "Random.h" // https://www.learncpp.com/cpp-tutorial/global-random-numbers-random-h/
#include <array>
#include <iostream>
#include <string>
#include <string_view>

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

int main()
{
    for (int i{0}; i < 10; ++i)
    {
        // 创建一个随机类型的怪物
        Monster m{Monster::getRandomMonster()};
        std::cout << "A " << m.getName() << " (" << m.getSymbol() << ") was created.\n";
    }

    return 0;
}