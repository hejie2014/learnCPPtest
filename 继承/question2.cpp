/*
f) We’re finally set to write our game logic!
我们终于可以开始编写游戏逻辑了！

Here are the rules for the game:
游戏规则如下：

The player encounters one randomly generated monster at a time.
玩家每次遇到一个随机生成的怪物。
For each monster, the player has two choices: (R)un or (F)ight.
对于每只怪物，玩家有两个选择：(R)逃跑或(F)战斗。
If the player decides to Run, they have a 50% chance of escaping.
如果玩家决定逃跑，他们有 50%的几率成功逃脱。
If the player escapes, they move to the next encounter with no ill effects.
如果玩家逃脱，他们将进入下一次遭遇，且不会产生任何不良后果。
If the player does not escape, the monster gets a free attack, and the player chooses their next action.
如果玩家没有逃脱，怪物将获得一次免费攻击，玩家则选择下一步行动。
If the player chooses to fight, the player attacks first. The monster’s health is reduced by the player’s damage.
如果玩家选择战斗，玩家将先发起攻击。怪物的生命值将被玩家的伤害值减少。
If the monster dies, the player takes any gold the monster is carrying. The player also levels up, increasing their level and damage by 1.
如果怪物死亡，玩家将获得怪物携带的所有金币。玩家的等级也会提升一级，伤害值增加一级。
If the monster does not die, the monster attacks the player back. The player’s health is reduced by the monster’s damage.
如果怪物没有死亡，怪物会反击玩家。玩家的生命值会被怪物的伤害值减少。
The game ends when the player has died (loss) or reached level 20 (win)
当玩家死亡（失败）或达到 20 级（胜利）时，游戏结束
If the player dies, the game should tell the player what level they were and how much gold they had.
如果玩家死亡，游戏应该告诉玩家他们的等级以及拥有的金币数量。
If the player wins, the game should tell the player they won, and how much gold they had
如果玩家获胜，游戏应该告诉玩家他们赢了，以及他们拥有的金币数量
*/

/*
Here’s a sample game session:
这是一场示例游戏会话：

Enter your name: Alex  请输入你的名字：Alex
Welcome, Alex  欢迎你，亚历克斯
You have encountered a slime (s).
你遇到了一只史莱姆（s）。
(R)un or (F)ight: f  （R）跑或（F）战：f
You hit the slime for 1 damage.
你对史莱姆造成了 1 点伤害。
You killed the slime.  你杀死了史莱姆。
You are now level 2.
你现在是二级。
You found 10 gold.  你找到 10 个金币。
You have encountered a dragon (D).
你遇到了一条龙（D）。
(R)un or (F)ight: r  （R）跑还是（F）战：r
You failed to flee.  你未能逃脱。
The dragon hit you for 4 damage.
龙对你造成了 4 点伤害。
(R)un or (F)ight: r  （R）跑或（F）战：r
You successfully fled.  你成功逃脱了。
You have encountered a orc (o).
你遇到了一只兽人（o）。
(R)un or (F)ight: f  （R）跑还是（F）战：f
You hit the orc for 2 damage.
你对兽人造成了 2 点伤害。
The orc hit you for 2 damage.
兽人对你造成了 2 点伤害。
(R)un or (F)ight: f  (R)运行或（F）战斗：f
You hit the orc for 2 damage.
你对兽人造成了 2 点伤害。
You killed the orc.  你杀死了兽人。
You are now level 3.
你现在是三级。
You found 25 gold.  你找到 25 金币。
You have encountered a dragon (D).
你遇到了一条龙（D）。
(R)un or (F)ight: r  （R）跑还是（F）战：r
You failed to flee.  你未能逃跑。
The dragon hit you for 4 damage.
巨龙对你造成了 4 点伤害。
You died at level 3 and with 35 gold.
你在等级 3 时死亡，拥有 35 金币。
Too bad you can’t take it with you!
可惜你不能带走它！

Hint: Create 4 functions:
提示：创建 4 个函数：

The main() function should handle game setup (creating the Player) and the main game loop.
main()函数应负责游戏的设置（创建玩家）和主游戏循环。
fightMonster() handles the fight between the Player and a single Monster, including asking the player what they want to do, handling the run or fight cases.
fightMonster() 负责处理玩家与单个怪物之间的战斗，包括询问玩家想要做什么，以及处理逃跑或战斗的情况。
attackMonster() handles the player attacking the monster, including leveling up.
attackMonster() 处理玩家攻击怪物的操作，包括升级。
attackPlayer() handles the monster attacking the player.
attackPlayer() 负责怪物攻击玩家。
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
        // 提示玩家杀死怪物
        std::cout << "You killed the " << monster.getName() << ".\n";
        // 玩家升级
        player.levelUp();
        // 打印玩家升级后的信息;等级和金币数量
        std::cout << "You are now level " << player.getLevel() << ".\n";
        std::cout << "You found " << monster.getGold() << " gold.\n";
        // 将怪物的金币给玩家
        player.addGold(monster.getGold());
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
        std::cout << "(R)un or (F)ight: ";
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

/*
g) Extra credit:  额外学分：
Reader Tom didn’t sharpen his sword enough to defeat the mighty dragon. Help him by implementing the following potions in different sizes:
读者汤姆没有将他的剑磨得足够锋利，无法击败强大的巨龙。请帮助他，制作不同尺寸的以下药水：

Type  类型	Effect (Small)  效果（小）	Effect (Medium)  效果（中等）	Effect (Large)  效果（大）
Health  健康	+2 Health  +2 生命值	+2 Health  +2 生命值	+5 Health  +5 生命值
Strength  力量	+1 Damage  +1 伤害	+1 Damage  +1 伤害	+1 Damage  +1 伤害
Poison  毒药	-1 Health  -1 健康	-1 Health  -1 健康	-1 Health  -1 健康
Feel free to get creative and add more potions or change their effects!
尽情发挥创意，加入更多的药水或改变它们的效果吧！

The player has a 30% chance of finding a potion after every won fight and has the choice between drinking or not drinking it. If the player doesn’t drink the potion, it disappears. The player doesn’t know what type of potion was found until the player drinks it, at which point the type and size of the potion is revealed and the effect is applied.
玩家在每场胜利的战斗后有 30%的几率找到一瓶药水，并可以选择是否喝掉它。如果玩家不喝药水，它就会消失。玩家在喝药水之前不知道药水的类型，只有在喝下后，药水的类型和大小才会被揭示，并且效果会被应用。

In the following example, the player found a poison potion and died from drinking it (Poison was much more damaging in this example)
在以下示例中，玩家发现了一瓶毒药，并因饮用而死亡（在这个示例中，毒药的伤害要大得多）

You have encountered a slime (s).
(R)un or (F)ight: f
You hit the slime for 1 damage.
You killed the slime.
You are now level 2.
You found 10 gold.
You found a mythical potion! Do you want to drink it? [y/n]: y
You drank a Medium potion of Poison
You died at level 2 and with 10 gold.
Too bad you can't take it with you!


Hint: Add a Potion class that has a type and size member variable, along with a member function that returns its name and a static member function the creates a random Potion, similar to the getRandomMonster() function.
提示：添加一个 Potion 类，该类具有类型和大小成员变量，以及一个返回其名称的成员函数和一个创建随机 Potion 的静态成员函数，类似于 getRandomMonster() 函数。
In the Player class, add a drinkPotion() member function the applies the potion’s effect.
在 Player 类中添加一个 drinkPotion() 成员函数，用于应用药水的效果。
*/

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
        std::cout << "(R)un or (F)ight: ";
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