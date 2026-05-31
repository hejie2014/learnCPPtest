#include <string>
#include <string_view>

class Animal // This Animal is an abstract base class
{
protected:
    std::string m_name{};

public:
    Animal(std::string_view name)
        : m_name{name}
    {
    }

    const std::string &getName() const { return m_name; }
    // 纯虚函数
    virtual std::string_view speak() const = 0; // note that speak is now a pure virtual function

    virtual ~Animal() = default;
};
/*
这里有几个需要注意的地方。首先，speak() 现在是一个纯虚函数。这意味着 Animal 现在是一个抽象基类，无法被实例化。因此，我们不再需要将构造函数设为 protected（不过这样做也无妨）。其次，由于我们的 Cow 类继承自 Animal，但我们没有定义 Cow::speak()，所以 Cow 也是一个抽象基类。现在当我们尝试编译这段代码时：
*/
#include <iostream>
#include <string>
#include <string_view>

class Animal // This Animal is an abstract base class
{
protected:
    std::string m_name{};

public:
    Animal(std::string_view name)
        : m_name{name}
    {
    }

    const std::string &getName() const { return m_name; }
    virtual std::string_view speak() const = 0; // note that speak is now a pure virtual function

    virtual ~Animal() = default;
};

class Cow : public Animal
{
public:
    Cow(std::string_view name)
        : Animal{name}
    {
    }

    // We forgot to redefine speak
};

int main()
{
    Cow cow{"Betsy"};
    std::cout << cow.getName() << " says " << cow.speak() << '\n';

    return 0;
}
/*
The compiler will give us an error because Cow is an abstract base class and we can not create instances of abstract base classes:
编译器会报错，因为 Cow 是抽象基类，而我们无法创建抽象基类的实例

prog.cc:35:9: error: variable type 'Cow' is an abstract class
   35 |     Cow cow{ "Betsy" };
      |         ^
prog.cc:17:30: note: unimplemented pure virtual method 'speak' in 'Cow'
   17 |     virtual std::string_view speak() const = 0; // note that speak is now a pure virtual function
      |                              ^
This tells us that we will only be able to instantiate Cow if Cow provides a body for speak().
这告诉我们，只有当 Cow 为 speak() 提供了函数体时，我们才能实例化 Cow。
*/
#include <iostream>
#include <string>
#include <string_view>

class Animal // This Animal is an abstract base class
{
protected:
    std::string m_name{};

public:
    Animal(std::string_view name)
        : m_name{name}
    {
    }

    const std::string &getName() const { return m_name; }
    virtual std::string_view speak() const = 0; // note that speak is now a pure virtual function

    virtual ~Animal() = default;
};

class Cow : public Animal
{
public:
    Cow(std::string_view name)
        : Animal(name)
    {
    }

    std::string_view speak() const override { return "Moo"; }
};

int main()
{
    Cow cow{"Betsy"};
    std::cout << cow.getName() << " says " << cow.speak() << '\n';

    return 0;
}