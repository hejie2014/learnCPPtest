/*
现在我们可以创建一个随机怪物生成器。让我们思考一下我们的 MonsterGenerator 将如何工作。理想情况下，我们会要求它给我们一个 Monster ，它会为我们随机生成一个。由于 MonsterGenerator 没有任何状态，这很适合作为一个命名空间。

Create a MonsterGenerator namespace. Create function within named generate(). This should return a Monster. For now, make it return Monster{ Monster::skeleton, "Bones", "*rattle*", 4};
创建一个 MonsterGenerator 命名空间。在其中创建一个名为 generate() 的函数。该函数应返回一个 Monster 。目前，让它返回 Monster{ Monster::skeleton, "Bones", "*rattle*", 4} ；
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
    std::string m_name{};
    std::string m_roar{};
    int m_hitPoints{};

public:
    Monster(Type type, std::string_view name, const std::string &roar, int hitPoints)
        : m_type{type}, m_name{name}, m_roar{roar}, m_hitPoints{hitPoints}
    {
    }

    constexpr std::string_view getTypeString() const
    {
        switch (m_type)
        {
        case Type::dragon:
            return "dragon";
        case Type::goblin:
            return "goblin";
        case Type::ogre:
            return "ogre";
        case Type::orc:
            return "orc";
        case Type::skeleton:
            return "skeleton";
        case Type::troll:
            return "troll";
        case Type::vampire:
            return "vampire";
        case Type::zombie:
            return "zombie";
        default:
            return "???";
        }
    }

    void print() const
    {
        if (m_hitPoints <= 0)
            std::cout << m_name << " is dead.\n";
        else
            std::cout << m_name << " the " << getTypeString() << " has " << m_hitPoints << " hit points and says " << m_roar << ".\n";
    }
};

namespace MonsterGenerator
{
    Monster generate()
    {
        return Monster{Monster::skeleton, "Bones", "*rattle*", 4};
    }
};

int main()
{
    Monster m{MonsterGenerator::generate()};
    m.print();

    return 0;
}
// 向 MonsterGenerator 命名空间添加两个函数。 getName(int) 将接收一个介于 0 到 5（含）之间的数字，并返回你选择的一个名字。 getRoar(int) 也将接收一个介于 0 到 5（含）之间的数字，并返回你选择的一种吼叫声。同时更新你的 generate() 函数，使其调用 getName(0) 和 getRoar(0) 。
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

namespace MonsterGenerator
{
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

    Monster generate()
    {
        return Monster{Monster::skeleton, getName(0), getRoar(0), 4};
    }

};

int main()
{
    Monster m{MonsterGenerator::generate()};
    m.print();

    return 0;
}
// 现在我们来随机化生成的怪物。从 8.15 节《全局随机数（Random.h）》中获取"Random.h"代码，将其保存为 Random.h。然后使用 Random::get() 生成随机的怪物类型、随机名称、随机吼叫声以及随机生命值（范围在 1 到 100 之间）。
#include "Random.h"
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

namespace MonsterGenerator
{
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

    Monster generate()
    {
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