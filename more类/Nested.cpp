#include <iostream>

class Fruit
{
public:
    // FruitType has been moved inside the class, under the public access specifier
    // We've also renamed it Type and made it an enum rather than an enum class
    enum Type
    {
        apple,
        banana,
        cherry
    };
    // 将枚举类型放在类内部，作为成员变量
    // 最后，我们将枚举类型从有作用域改为无作用域。由于类本身现在充当作用域区域，再使用有作用域的枚举器就有些多余了。改为无作用域枚举意味着我们可以通过 Fruit::apple 访问枚举器，而不必像使用有作用域枚举器时那样使用更长的 Fruit::Type::apple 。
private:
    Type m_type{};
    int m_percentageEaten{0};

public:
    Fruit(Type type) : m_type{type}
    {
    }

    Type getType() { return m_type; }
    int getPercentageEaten() { return m_percentageEaten; }

    bool isCherry() { return m_type == cherry; } // Inside members of Fruit, we no longer need to prefix enumerators with FruitType::
};

int main()
{
    // Note: Outside the class, we access the enumerators via the Fruit:: prefix now
    // 使用Fruit::前缀来访问枚举成员
    Fruit apple{Fruit::apple};

    if (apple.getType() == Fruit::apple)
        std::cout << "I am an apple";
    else
        std::cout << "I am not an apple";

    return 0;
}
//
#include <iostream>

enum class FruitType
{
    apple,
    banana,
    cherry
};

class Fruit
{
private:
    FruitType m_type{};
    int m_percentageEaten{0};

public:
    Fruit(FruitType type) : m_type{type}
    {
    }

    FruitType getType() { return m_type; }
    int getPercentageEaten() { return m_percentageEaten; }

    bool isCherry() { return m_type == FruitType::cherry; }
};

int main()
{
    Fruit apple{FruitType::apple};

    if (apple.getType() == FruitType::apple)
        std::cout << "I am an apple";
    else
        std::cout << "I am not an apple";

    return 0;
}