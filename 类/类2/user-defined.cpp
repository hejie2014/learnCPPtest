#include <iostream>
#include <string>
#include <string_view>

class Employee
{
private:
    std::string m_name{};

public:
    Employee(std::string_view name)
        : m_name{name}
    {
    }

    const std::string &getName() const { return m_name; }
};

void printEmployee(Employee e) // has an Employee parameter
{
    std::cout << e.getName();
}

int main()
{
    printEmployee("Joe"); // we're supplying an string literal argument

    return 0;
}
/*
期间需要转换两次；const char*-> string view-> Employee
但用户定义转换只能一次

在这个版本中，我们将 Foo 类替换为了 Employee 类。 printEmployee 有一个 Employee 参数，我们传入了一个 C 风格字符串字面量。并且我们有一个转换构造函数： Employee(std::string_view) 。
你可能会惊讶地发现这个版本无法编译。原因很简单：执行隐式转换时只能应用一次用户定义的转换，而这个示例需要两次转换。首先，我们的 C 风格字符串字面量必须转换为 std::string_view （使用 std::string_view 转换构造函数），然后我们的 std::string_view 必须转换为 Employee （使用 Employee(std::string_view) 转换构造函数）。

有两种方法可以使这个示例正常工作：

Use a std::string_view literal:  使用 std::string_view 字面量：
int main()
{
    using namespace std::literals;
    printEmployee( "Joe"sv); // now a std::string_view literal

    return 0;
}
This works because only one user-defined conversion is now required (from std::string_view to Employee).
这之所以可行，是因为现在只需要一次用户自定义转换（从 std::string_view 到 Employee ）。

Explicitly construct an Employee rather than implicitly create one:
显式构造一个 Employee ，而非隐式创建一个
int main()
{
    printEmployee(Employee{ "Joe" });

    return 0;
}
This also works because only one user-defined conversion is now required (from the string literal to the std::string_view used to initialize the Employee object). Passing our explicitly constructed Employee object to the function does not require a second conversion to take place.
这也行得通，因为现在只需要一次用户定义的转换（从字符串字面量到用于初始化 Employee 对象的 std::string_view ）。将我们显式构造的 Employee 对象传递给函数不需要进行第二次转换。
*/