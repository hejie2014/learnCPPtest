#include <iostream>
#include <string>
#include <string_view>

class Employee
{
private:
    std::string m_name{"???"};
    int m_id{0};
    bool m_isManager{false};

public:
    Employee(std::string_view name, int id)
        : m_name{name}, m_id{id} // this constructor initializes name and id
    {
        std::cout << "Employee " << m_name << " created\n"; // our print statement is back here
    }

    Employee(std::string_view name, int id, bool isManager)
        : m_isManager{isManager} // this constructor initializes m_isManager
    {
        // Call Employee(std::string_view, int) to initialize m_name and m_id
        Employee(name, id); // this doesn't work as expected!
    }

    const std::string &getName() const { return m_name; }
};

int main()
{
    Employee e2{"Dave", 42, true};
    std::cout << "e2 has name: " << e2.getName() << "\n"; // print e2.m_name
}
/*
Employee Dave created
e2 has name: ???
尽管 Employee Dave created 已打印，但在 e2 构造完成后， e2.m_name 似乎仍被设置为其初始值 "???" 。这怎么可能呢？
我们原本期望 Employee(name, id) 调用构造函数以继续初始化当前隐式对象（ e2 ）。但一旦成员初始化列表执行完毕，类对象的初始化就完成了。当我们开始执行构造函数体时，再进行更多初始化已经为时已晚。
当从函数体内调用时，看似对构造函数的调用通常会创建并直接初始化一个临时对象（在另一种情况下，你会收到编译错误）。在上面的例子中， Employee(name, id); 创建了一个临时（未命名）的 Employee 对象。这个临时对象的 m_name 被设置为 Dave ，并且它打印了 Employee Dave created 。随后该临时对象被销毁。 e2 的 m_name 或 m_id 从未从默认值改变过。
不应从其他函数的函数体内直接调用构造函数。这样做要么会导致编译错误，要么会直接初始化一个临时对象。
If you do want a temporary object, prefer list-initialization (which makes it clear you are intending to create an object).
如果你确实需要一个临时对象，优先使用列表初始化（这能明确表明你是在创建对象）。
*/

// 委托构造函数
#include <iostream>
#include <string>
#include <string_view>

class Employee
{
private:
    std::string m_name{"???"};
    int m_id{0};

public:
    // 关于委托构造函数的一些额外说明。首先，委托给另一个构造函数的构造函数本身不允许进行任何成员初始化。因此，你的构造函数要么委托，要么初始化，但不能同时进行。其次，委托构造函数不能直接或间接地委托给自己，否则会导致无限递归调用。
    Employee(std::string_view name)
        : Employee{name, 0} // delegate initialization to Employee(std::string_view, int) constructor
    {
    }

    Employee(std::string_view name, int id)
        : m_name{name}, m_id{id} // actually initializes the members
    {
        std::cout << "Employee " << m_name << " created\n";
    }
};

int main()
{
    Employee e1{"James"};
    Employee e2{"Dave", 42};
}
/*
当 e1 { "James" } 被初始化时，参数 name 设为 "James" 的匹配构造函数 Employee(std::string_view) 被调用。该构造函数的成员初始化列表将初始化委托给另一个构造函数，因此随后调用 Employee(std::string_view, int) 。 name 的值（ "James" ）作为第一个参数传递，字面量 0 作为第二个参数传递。被委托构造函数的成员初始化列表随后初始化成员变量。接着执行被委托构造函数的函数体。然后控制权返回给初始构造函数，执行其（空的）函数体。最后，控制权返回给调用者。
这种方法的缺点在于有时需要重复初始化值。在委托给 Employee(std::string_view, int) 构造函数时，我们需要为 int 参数提供一个初始化值。由于无法引用默认成员初始化器，我们不得不硬编码字面量 0 。
关于委托构造函数的一些额外说明。首先，委托给另一个构造函数的构造函数本身不允许进行任何成员初始化。因此，你的构造函数要么委托，要么初始化，但不能同时进行。其次，委托构造函数不能直接或间接地委托给自己，否则会导致无限递归调用。

*/