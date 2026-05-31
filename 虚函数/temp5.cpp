/*
This paradigm can be useful when you want your base class to provide a default implementation for a function, but still force any derived classes to provide their own implementation. However, if the derived class is happy with the default implementation provided by the base class, it can simply call the base class implementation directly. For example:
当您希望基类为某个函数提供默认实现，但仍强制所有派生类提供自己的实现时，这种范式非常有用。不过，如果派生类对基类提供的默认实现感到满意，它可以直接调用基类的实现。例如：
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
        : m_name(name)
    {
    }

    const std::string &getName() const { return m_name; }
    virtual std::string_view speak() const = 0; // note that speak is a pure virtual function

    virtual ~Animal() = default;
};

std::string_view Animal::speak() const
{
    return "buzz"; // some default implementation
}

class Dragonfly : public Animal
{

public:
    Dragonfly(std::string_view name)
        : Animal{name}
    {
    }

    std::string_view speak() const override // this class is no longer abstract because we defined this function
    {
        return Animal::speak(); // use Animal's default implementation
    }
};

int main()
{
    Dragonfly dfly{"Sally"};
    std::cout << dfly.getName() << " says " << dfly.speak() << '\n';

    return 0;
}
/*
The above code prints:  上述代码输出：

Sally says buzz
This capability isn’t used very commonly.
这种能力并不常用。

A destructor can be made pure virtual, but must be given a definition so that it can be called when a derived object is destructed.
析构函数可以设为纯虚函数，但必须提供定义，以便在派生对象被销毁时能够调用它。
*/