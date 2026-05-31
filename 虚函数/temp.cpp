#include <iostream>
#include <string_view>
#include <string>

class Animal
{
protected:
    std::string m_name;

    // We're making this constructor protected because
    // we don't want people creating Animal objects directly,
    // but we still want derived classes to be able to use it.
    Animal(std::string_view name)
        : m_name{name}
    {
    }

    // To prevent slicing (covered later)
    Animal(const Animal &) = delete;
    Animal &operator=(const Animal &) = delete;

public:
    std::string_view getName() const { return m_name; }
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

int main()
{
    const Cat cat{"Fred"};
    std::cout << "cat is named " << cat.getName() << ", and it says " << cat.speak() << '\n';

    const Dog dog{"Garbo"};
    std::cout << "dog is named " << dog.getName() << ", and it says " << dog.speak() << '\n';

    const Animal *pAnimal{&cat};
    std::cout << "pAnimal is named " << pAnimal->getName() << ", and it says " << pAnimal->speak() << '\n';
    // 改变指针指向；使pAnimal指向dog；始终代用Animal::speak()，而不是Dog::speak()或Cat::speak()
    pAnimal = &dog;
    std::cout << "pAnimal is named " << pAnimal->getName() << ", and it says " << pAnimal->speak() << '\n';

    return 0;
}
/*
This produces the result:
这会产生以下结果：

cat is named Fred, and it says Meow
dog is named Garbo, and it says Woof
pAnimal is named Fred, and it says ???
pAnimal is named Garbo, and it says ???
We see the same issue here. Because pAnimal is an Animal pointer, it can only see the Animal portion of the class. Consequently, pAnimal->speak() calls Animal::speak() rather than the Dog::Speak() or Cat::speak() function.
我们在这里也遇到了同样的问题。因为 pAnimal 是一个 Animal 指针，它只能看到类中的 Animal 部分。因此， pAnimal->speak() 调用的是 Animal::speak() 而不是 Dog::Speak() 或 Cat::speak() 函数。
*/