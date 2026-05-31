#include <iostream>
#include <string>
#include <string_view>

class Animal
{
protected:
    std::string m_name{};

    // We're making this constructor protected because
    // we don't want people creating Animal objects directly,
    // but we still want derived classes to be able to use it.
    Animal(std::string_view name)
        : m_name{name}
    {
    }

public:
    const std::string &getName() const { return m_name; }
    std::string_view speak() const { return "???"; }
};

class Cat : public Animal
{
public:
    Cat(std::string_view name)
        : Animal{name}
    {
    }

    std::string_view speak() const { return "Meow"; }
};

class Dog : public Animal
{
public:
    Dog(std::string_view name)
        : Animal{name}
    {
    }

    std::string_view speak() const { return "Woof"; }
};

void report(const Animal &animal)
{
    std::cout << animal.getName() << " says " << animal.speak() << '\n';
}

int main()
{
    Cat cat{"Fred"};
    Dog dog{"Garbo"};

    report(cat);
    report(dog);

    return 0;
}

/*
Fred says ???
Garbo says ???
*/

#include <iostream>
#include <string>
#include <string_view>

class Animal
{
protected:
    std::string m_name{};

    // We're making this constructor protected because
    // we don't want people creating Animal objects directly,
    // but we still want derived classes to be able to use it.
    Animal(std::string_view name)
        : m_name{name}
    {
    }

public:
    const std::string &getName() const { return m_name; }
    virtual std::string_view speak() const { return "???"; }
};

class Cat : public Animal
{
public:
    Cat(std::string_view name)
        : Animal{name}
    {
    }

    virtual std::string_view speak() const { return "Meow"; }
};

class Dog : public Animal
{
public:
    Dog(std::string_view name)
        : Animal{name}
    {
    }

    virtual std::string_view speak() const { return "Woof"; }
};

void report(const Animal &animal)
{
    std::cout << animal.getName() << " says " << animal.speak() << '\n';
}

int main()
{
    Cat cat{"Fred"};
    Dog dog{"Garbo"};
    // 传入的是基类指针，但是调用的是派生类的方法
    report(cat);
    report(dog);

    return 0;
}
/*
Fred says Meow
Garbo says Woof

当计算 animal.speak() 时，程序会注意到 Animal::speak() 是一个虚函数。在 animal 引用 Cat 对象的 Animal 部分的情况下，程序会查看 Animal 和 Cat 之间的所有类，看是否能找到更派生类的函数。在这种情况下，它找到了 Cat::speak()。而在 animal 引用 Dog 对象的 Animal 部分的情况下，程序会将函数调用解析为 Dog::speak()。
*/