// 首先，创建一个名为 MonsterType 的怪物类型限定作用域枚举。包含以下怪物类型：龙、哥布林、食人魔、兽人、骷髅、巨魔、吸血鬼和僵尸。添加一个额外的 maxMonsterTypes 枚举器，以便我们可以统计有多少个枚举器。
enum class MonsterType
{
    dragon,
    goblin,
    ogre,
    orc,
    skeleton,
    troll,
    vampire,
    zombie,
    maxMonsterTypes,
};
// 现在，让我们创建 Monster 类。我们的 Monster 将有 4 个属性（成员变量）：类型（ MonsterType ）、名称（ std::string ）、吼叫声（ std::string ）和生命值（ int ）。
#include <string>

enum class MonsterType
{
    dragon,
    goblin,
    ogre,
    orc,
    skeleton,
    troll,
    vampire,
    zombie,
    maxMonsterTypes,
};

class Monster
{
private:
    MonsterType m_type{};
    std::string m_name{"???"};
    std::string m_roar{"???"};
    int m_hitPoints{};
};
// ) enum class MonsterType 是 Monster 特有的，因此将 MonsterType 设为 Monster 内部的嵌套非限定作用域枚举，并将其重命名为 Type
#include <string>

class Monster
{
public:
    enum Type
    {
        dragon,
        goblin,
        ogre,
        orc,
        skeleton,
        troll,
        vampire,
        zombie,
        maxMonsterTypes,
    };

private:
    Type m_type{};
    std::string m_name{"???"};
    std::string m_roar{"???"};
    int m_hitPoints{};
};
// 创建一个构造函数，允许你初始化所有成员变量。
#include <string>
#include <string_view>

class Monster
{
public:
    enum Type
    {
        dragon,
        goblin,
        ogre,
        orc,
        skeleton,
        troll,
        vampire,
        zombie,
        maxMonsterTypes,
    };

private:
    Type m_type{};
    std::string m_name{"???"};
    std::string m_roar{"???"};
    int m_hitPoints{};

public:
    Monster(Type type, std::string_view name, std::string_view roar, int hitPoints)
        : m_type{type}, m_name{name}, m_roar{roar}, m_hitPoints{hitPoints}
    {
    }
};

int main()
{
    Monster skeleton{Monster::skeleton, "Bones", "*rattle*", 4};

    return 0;
}
// 现在我们希望能够打印出怪物信息以验证其正确性。编写两个函数：一个名为 getTypeString() ，用于将怪物类型以字符串形式返回；另一个名为 print() ，其输出应与下方示例程序中的结果一致。
/*
int main()
{
    Monster skeleton{ Monster::skeleton, "Bones", "*rattle*", 4 };
    skeleton.print();
    Monster vampire{ Monster::vampire, "Nibblez", "*hiss*", 0 };
    vampire.print();
    return 0;
}
并打印：
Bones the skeleton has 4 hit points and says *rattle*.
Nibblez the vampire is dead.

*/
#include <iostream>
#include <string>
#include <string_view>

class Monster
{
public:
    enum Type
    {
        dragon,
        goblin,
        ogre,
        orc,
        skeleton,
        troll,
        vampire,
        zombie,
        maxMonsterTypes,
    };

private:
    Type m_type{};
    std::string m_name{"???"};
    std::string m_roar{"???"};
    int m_hitPoints{};

public:
    Monster(Type type, std::string_view name, std::string_view roar, int hitPoints)
        : m_type{type}, m_name{name}, m_roar{roar}, m_hitPoints{hitPoints}
    {
    }

    constexpr std::string_view getTypeString() const
    {
        switch (m_type)
        {
        case dragon:
            return "dragon";
        case goblin:
            return "goblin";
        case ogre:
            return "ogre";
        case orc:
            return "orc";
        case skeleton:
            return "skeleton";
        case troll:
            return "troll";
        case vampire:
            return "vampire";
        case zombie:
            return "zombie";
        default:
            return "???";
        }
    }

    void print() const
    {
        std::cout << m_name << " the " << getTypeString();

        if (m_hitPoints <= 0)
            std::cout << " is dead.\n";
        else
            std::cout << " has " << m_hitPoints << " hit points and says " << m_roar << ".\n";
    }
};

int main()
{
    Monster skeleton{Monster::skeleton, "Bones", "*rattle*", 4};
    skeleton.print();

    Monster vampire{Monster::vampire, "Nibblez", "*hiss*", 0};
    vampire.print();

    return 0;
}