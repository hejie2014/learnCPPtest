#include "Random.h"
#include <iostream>
#include <string>
#include <string_view>

class Monster
{
public:
    // 创建一个名为 MonsterType 的怪物类型限定作用域枚举。包含以下怪物类型：龙、哥布林、食人魔、兽人、骷髅、巨魔、吸血鬼和僵尸。添加一个额外的 maxMonsterTypes 枚举器，以便我们可以统计有多少个枚举器。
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
        maxMonsterTypes, // 可以知道怪物的类型数量
    };

private:
    //  Monster 将有 4 个属性（成员变量）：类型（ MonsterType ）、名称（ std::string ）、吼叫声（ std::string ）和生命值（ int ）。
    Type m_type{};
    std::string m_name{"???"};
    std::string m_roar{"???"};
    int m_hitPoints{};

public:
    // 构造函数
    Monster(Type type, std::string_view name, std::string_view roar, int hitPoints)
        : m_type{type}, m_name{name}, m_roar{roar}, m_hitPoints{hitPoints}
    {
    }
    //  根据怪物的类型返回对应的字符串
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
    // 打印怪物的相关信息
    void print() const
    {
        std::cout << m_name << " the " << getTypeString();
        // 根据血量打印不同的文本
        if (m_hitPoints <= 0)
            std::cout << " is dead.\n";
        else
            std::cout << " has " << m_hitPoints << " hit points and says " << m_roar << ".\n";
    }
};
// 创建一个随机怪物生成器。让我们思考一下我们的 MonsterGenerator 将如何工作。理想情况下，我们会要求它给我们一个 Monster ，它会为我们随机生成一个。由于 MonsterGenerator 没有任何状态，这很适合作为一个命名空间。
namespace MonsterGenerator
{
    // 根据传入的整数返回对应的怪物名字
    std::string_view getName(int n)
    {
        switch (n)
        {
        case 0:
            return "Blarg";
        case 1:
            return "Moog";
        case 2:
            return "Pksh";
        case 3:
            return "Tyrn";
        case 4:
            return "Mort";
        case 5:
            return "Hans";
        default:
            return "???";
        }
    }
    // 根据传入的整数返回对应的怪物名字
    std::string_view getRoar(int n)
    {
        switch (n)
        {
        case 0:
            return "*ROAR*";
        case 1:
            return "*peep*";
        case 2:
            return "*squeal*";
        case 3:
            return "*whine*";
        case 4:
            return "*growl*";
        case 5:
            return "*burp*";
        default:
            return "???";
        }
    }
    // 怪物生成函数;返回一个Monster对象
    Monster generate()
    {
        // static_cast<Monster::Type>(Random::get(0, Monster::maxMonsterTypes - 1)
        // Monster::maxMonsterTypes - 1 ==> 正确的怪物类型
        // Random::get(0, Monster::maxMonsterTypes - 1 => 生成一个随机数
        // static_cast<Monster::Type>()==> 转为Monster::Type类型（枚举类型）
        return Monster{
            static_cast<Monster::Type>(Random::get(0, Monster::maxMonsterTypes - 1)),
            getName(Random::get(0, 5)),
            getRoar(Random::get(0, 5)),
            Random::get(1, 100)};
    }

};

int main()
{
    Monster m{MonsterGenerator::generate()};
    m.print();

    return 0;
}