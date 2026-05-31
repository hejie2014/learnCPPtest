#include <iostream>

class Base
{
public:
    int m_id{};

    Base(int id = 0)
        : m_id{id}
    {
        std::cout << "Base\n";
    }

    int getId() const { return m_id; }
};

class Derived : public Base
{
public:
    double m_cost{};

    Derived(double cost = 0.0)
        : m_cost{cost}
    {
        std::cout << "Derived\n";
    }

    double getCost() const { return m_cost; }
};

int main()
{
    std::cout << "Instantiating Base\n";
    // 调用Base的构造函数
    Base base;

    std::cout << "Instantiating Derived\n";
    // 1.先调用Base的构造函数 2. 再调用Derived的构造函数
    Derived derived;
    /*
    Instantiating Base
     Base
     Instantiating Derived
     Base
     Derived
     As you can see, when we constructed Derived, the Base portion of Derived got constructed first. This makes sense: logically, a child can not exist without a parent. It’s also the safe way to do things: the child class often uses variables and functions from the parent, but the parent class knows nothing about the child. Instantiating the parent class first ensures those variables are already initialized by the time the derived class is created and ready to use them.
 如你所见，当我们构造 Derived 时，Derived 中的 Base 部分会先被构造。这很合理：从逻辑上讲，没有父类，子类就无法存在。这也是安全的做法：子类经常使用父类的变量和函数，但父类对子类一无所知。先实例化父类可以确保在派生类创建并准备使用这些变量时，它们已经被初始化。
    */
    return 0;
}

//

#include <iostream>

class A
{
public:
    A()
    {
        std::cout << "A\n";
    }
};

class B : public A
{
public:
    B()
    {
        std::cout << "B\n";
    }
};

class C : public B
{
public:
    C()
    {
        std::cout << "C\n";
    }
};

class D : public C
{
public:
    D()
    {
        std::cout << "D\n";
    }
};
/*
请记住，C++ 总是先构造“最基础”或“最顶层”的基类。然后它会按顺序遍历继承树，依次构造每个后续的派生类。

Here’s a short program that illustrates the order of creation all along the inheritance chain.
以下是一个简短的程序，展示了整个继承链中对象的创建顺序。
*/

int main()
{
    std::cout << "Constructing A: \n";
    A a;

    std::cout << "Constructing B: \n";
    B b;

    std::cout << "Constructing C: \n";
    C c;

    std::cout << "Constructing D: \n";
    D d;
}

/*
Constructing A:
A
Constructing B:
A
B
Constructing C:
A
B
C
Constructing D:
A
B
C
D
*/